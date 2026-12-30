#include "engine_core.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <stdexcept>
int main() {
    assert(bt3::safe_add(21, 21) == 42);
    assert(bt3::safe_add(-10, 4) == -6);
    assert(!bt3::build_status().empty());
    bool caught = false;
    try { (void)bt3::safe_add(std::numeric_limits<std::int32_t>::max(), 1); }
    catch (const std::overflow_error&) { caught = true; }
    assert(caught);
    return 0;
}
