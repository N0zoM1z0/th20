#include "EffectParameters.hpp"

namespace th20 {

PackedColor::PackedColor() noexcept : value(0) {}
PackedColor::PackedColor(std::uint32_t initial) noexcept : value(initial) {}
std::uint32_t PackedColor::operator=(std::uint32_t input) {
    value = input;
    return input;
}
std::uint32_t PackedColor::get() const { return value; }

SelectionPulse::SelectionPulse() : enabled(0), radius(0) {}

} // namespace th20
