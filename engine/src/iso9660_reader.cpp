#include "iso9660_reader.hpp"
#include <algorithm>
#include <cctype>
#include <limits>

namespace bt3::iso9660 {
namespace {
constexpr std::size_t kSector = 2048;
constexpr std::size_t kPvdSector = 16;
std::uint16_t le16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>(p[0] | (static_cast<std::uint16_t>(p[1]) << 8));
}
std::uint32_t le32(const std::uint8_t* p) {
    return static_cast<std::uint32_t>(p[0]) |
        (static_cast<std::uint32_t>(p[1]) << 8) |
        (static_cast<std::uint32_t>(p[2]) << 16) |
        (static_cast<std::uint32_t>(p[3]) << 24);
}
std::uint32_t be32(const std::uint8_t* p) {
    return (static_cast<std::uint32_t>(p[0]) << 24) |
        (static_cast<std::uint32_t>(p[1]) << 16) |
        (static_cast<std::uint32_t>(p[2]) << 8) |
        static_cast<std::uint32_t>(p[3]);
}
std::string field(const std::uint8_t* p, std::size_t n) {
    std::string s(reinterpret_cast<const char*>(p), n);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\0')) s.pop_back();
    return s;
}
bool record(const std::uint8_t* p, std::size_t available, Entry& out) {
    if (available < 34 || p[0] < 34 || p[0] > available) return false;
    const std::size_t len = p[0], name_len = p[32];
    if (33 + name_len > len || name_len == 0) return false;
    out.extent_lba = le32(p + 2);
    out.byte_size = le32(p + 10);
    out.directory = (p[25] & 0x02U) != 0;
    if (name_len == 1 && (p[33] == 0 || p[33] == 1)) {
        out.name = p[33] == 0 ? "." : "..";
    } else {
        out.name.assign(reinterpret_cast<const char*>(p + 33), name_len);
        const auto version = out.name.find(';');
        if (version != std::string::npos) out.name.resize(version);
        std::transform(out.name.begin(), out.name.end(), out.name.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    }
    return true;
}
}
Result inspect(const std::vector<std::uint8_t>& image) {
    Result r;
    if (image.size() < (kPvdSector + 1) * kSector) {
        r.error = "Image too small for ISO-9660 primary volume descriptor";
        return r;
    }
    const auto* pvd = image.data() + kPvdSector * kSector;
    if (pvd[0] != 1 || std::string(reinterpret_cast<const char*>(pvd + 1), 5) != "CD001" || pvd[6] != 1) {
        r.error = "Primary ISO-9660 volume descriptor not found at sector 16";
        return r;
    }
    const auto sectors = le32(pvd + 80);
    if (sectors != be32(pvd + 84) || sectors == 0 ||
        static_cast<std::uint64_t>(sectors) * kSector > image.size()) {
        r.error = "Invalid or truncated ISO volume size";
        return r;
    }
    r.volume.system_id = field(pvd + 8, 32);
    r.volume.volume_id = field(pvd + 40, 32);
    r.volume.volume_sectors = sectors;
    Entry root;
    if (!record(pvd + 156, 34, root) || !root.directory) {
        r.error = "Invalid root directory record";
        return r;
    }
    const std::uint64_t start = static_cast<std::uint64_t>(root.extent_lba) * kSector;
    const std::uint64_t end = start + root.byte_size;
    if (end > image.size() || end > static_cast<std::uint64_t>(sectors) * kSector) {
        r.error = "Root directory extends beyond image bounds";
        return r;
    }
    r.volume.root = root;
    std::size_t pos = static_cast<std::size_t>(start);
    while (pos < end) {
        const std::uint8_t len = image[pos];
        if (len == 0) {
            pos = ((pos / kSector) + 1) * kSector;
            continue;
        }
        Entry e;
        const std::size_t remaining = static_cast<std::size_t>(end) - pos;
        if (!record(image.data() + pos, remaining, e)) {
            r.error = "Malformed directory record";
            return r;
        }
        if (e.name != "." && e.name != "..") r.root_entries.push_back(std::move(e));
        pos += len;
    }
    r.ok = true;
    return r;
}
std::string classify_disc_region(const std::vector<Entry>& entries) {
    for (const auto& e : entries) {
        const std::string& n = e.name;
        if (n.rfind("SLES_", 0) == 0 || n.rfind("SCES_", 0) == 0) return "PAL-compatible serial prefix (SLES/SCES)";
        if (n.rfind("SLUS_", 0) == 0 || n.rfind("SCUS_", 0) == 0) return "North American serial prefix (SLUS/SCUS)";
        if (n.rfind("SLPS_", 0) == 0 || n.rfind("SCPS_", 0) == 0) return "Japanese serial prefix (SLPS/SCPS)";
    }
    return "Region undetermined from root filenames";
}
}
