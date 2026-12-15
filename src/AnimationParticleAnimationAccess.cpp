#include "Animation.hpp"
#include <cstdint>
namespace th20 {
std::int32_t SprtInf::age_value() const {
    return static_cast<std::int32_t>(age);
}
std::uint32_t& SprtInf::color_ref() {
    return base.color;
}
}
