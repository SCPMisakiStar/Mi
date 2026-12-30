#include "iso9660_reader.hpp"
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: bt3_iso_inspector <disc.iso>\n";
        return 2;
    }
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) { std::cerr << "Cannot open input image\n"; return 2; }
    std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(file)), {});
    const auto result = bt3::iso9660::inspect(bytes);
    if (!result.ok) { std::cerr << "ISO inspection failed: " << result.error << "\n"; return 1; }
    std::cout << "Volume ID: " << result.volume.volume_id << "\n"
              << "System ID: " << result.volume.system_id << "\n"
              << "Volume sectors: " << result.volume.volume_sectors << "\n"
              << "Root entries: " << result.root_entries.size() << "\n"
              << "Serial/region hint: " << bt3::iso9660::classify_disc_region(result.root_entries) << "\n";
    for (const auto& entry : result.root_entries)
        std::cout << (entry.directory ? "[DIR] " : "[FILE] ") << entry.name
                  << " | LBA=" << entry.extent_lba << " | bytes=" << entry.byte_size << "\n";
    return 0;
}
