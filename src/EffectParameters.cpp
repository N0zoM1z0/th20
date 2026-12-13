#include "EffectParameters.hpp"

namespace th20 {

PackedColor::PackedColor() noexcept : value(0) {}
PackedColor::PackedColor(std::uint32_t initial) noexcept : value(initial) {}
std::uint32_t PackedColor::operator=(std::uint32_t input) {
    value = input;
    return input;
}
std::uint32_t PackedColor::get() const { return value; }

void PackedColor::average_rgb(const PackedColor& other) {
    channels.red = (static_cast<std::uint32_t>(channels.red) + other.channels.red) >> 1;
    channels.green = (static_cast<std::uint32_t>(channels.green) + other.channels.green) >> 1;
    channels.blue = (static_cast<std::uint32_t>(channels.blue) + other.channels.blue) >> 1;
}

SelectionPulse::SelectionPulse() noexcept : enabled(0), radius(0) {}

} // namespace th20
