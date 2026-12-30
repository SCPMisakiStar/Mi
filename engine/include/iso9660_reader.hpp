#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace bt3::iso9660 {
struct Entry {
    std::string name;
    std::uint32_t extent_lba{};
    std::uint32_t byte_size{};
    bool directory{};
};
struct VolumeInfo {
    std::string system_id;
    std::string volume_id;
    std::uint32_t volume_sectors{};
    Entry root;
};
struct Result {
    bool ok{};
    std::string error;
    VolumeInfo volume;
    std::vector<Entry> root_entries;
};
// Parses ISO-9660 metadata from an in-memory, 2048-byte-sector image.
// No game files are extracted or modified.
Result inspect(const std::vector<std::uint8_t>& image);
std::string classify_disc_region(const std::vector<Entry>& root_entries);
}
