#include "iso9660_reader.hpp"
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

static void put16(std::vector<std::uint8_t>& b, std::size_t p, std::uint16_t v) {
    b[p]=static_cast<std::uint8_t>(v); b[p+1]=static_cast<std::uint8_t>(v>>8);
}
static void put32both(std::vector<std::uint8_t>& b, std::size_t p, std::uint32_t v) {
    for (int i=0;i<4;++i) b[p+i]=static_cast<std::uint8_t>(v>>(8*i));
    for (int i=0;i<4;++i) b[p+4+i]=static_cast<std::uint8_t>(v>>(8*(3-i)));
}
static std::vector<std::uint8_t> make_iso() {
    std::vector<std::uint8_t> b(24*2048, 0);
    const std::size_t p=16*2048;
    b[p]=1; const char sig[]="CD001"; for(int i=0;i<5;++i)b[p+1+i]=sig[i]; b[p+6]=1;
    const char sys[]="PLAYSTATION"; for(int i=0;i<11;++i)b[p+8+i]=sys[i];
    const char vol[]="BT3_PAL_TEST"; for(int i=0;i<12;++i)b[p+40+i]=vol[i];
    put32both(b,p+80,24);
    // Root directory record: directory extent at sector 20, 2048 bytes.
    const std::size_t q=p+156; b[q]=34; put32both(b,q+2,20); put32both(b,q+10,2048);
    b[q+25]=2; b[q+32]=1; b[q+33]=0;
    const std::size_t d=20*2048;
    // One file record named SLES_123.45; ISO version suffix is omitted by parser.
    const char name[]="SLES_123.45;1"; const std::size_t nl=sizeof(name)-1;
    const std::size_t rec=33+nl+(nl%2==0?1:0);
    b[d]=static_cast<std::uint8_t>(rec); put32both(b,d+2,21); put32both(b,d+10,4096);
    b[d+25]=0; b[d+32]=static_cast<std::uint8_t>(nl);
    for(std::size_t i=0;i<nl;++i)b[d+33+i]=static_cast<std::uint8_t>(name[i]);
    return b;
}
int main() {
    auto image=make_iso();
    const auto r=bt3::iso9660::inspect(image);
    assert(r.ok);
    assert(r.volume.volume_id=="BT3_PAL_TEST");
    assert(r.root_entries.size()==1);
    assert(r.root_entries[0].name=="SLES_123.45");
    assert(bt3::iso9660::classify_disc_region(r.root_entries).find("PAL")!=std::string::npos);
    image.resize(100);
    assert(!bt3::iso9660::inspect(image).ok);
    return 0;
}
