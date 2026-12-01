#include "TextLine.hpp"

namespace th20 {

void AsciiInf::set_font(std::int32_t value) { font = value; }
void AsciiInf::set_layer(std::int32_t value) { layer = value; }
void AsciiInf::set_alpha(std::uint8_t value) {
    color_channels.alpha = value;
}
void AsciiInf::set_color(std::uint32_t value) { color = value; }
void AsciiInf::set_alignment(std::uint32_t x, std::uint32_t y) {
    align_x = x;
    align_y = y;
}

} // namespace th20
