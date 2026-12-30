#include "engine_core.hpp"
#include <limits>
#include <stdexcept>
namespace bt3 {
std::string build_status() { return "Nucleo C++ activo - BT3 Native Test 1"; }
std::int32_t safe_add(std::int32_t a, std::int32_t b) {
    if ((b > 0 && a > std::numeric_limits<std::int32_t>::max() - b) ||
        (b < 0 && a < std::numeric_limits<std::int32_t>::min() - b))
        throw std::overflow_error("safe_add: int32 overflow");
    return static_cast<std::int32_t>(a + b);
}
}
