// Solo ribbon segment fan palette: fills the colors, sets the first cell to
// 0x80FFFF80 and fills the radii with 32.0f.
#include "RibbonSoloGroup.hpp"
#include "EffectParameters.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
void RibbonSegment::initialize_fan_palette(std::uint32_t value) {
    auto* color_fields = &vertex_colors;
    PackedColor color(value);
    color_fields->fill(color);
    {
        auto* color_fields_again = &vertex_colors;
        (*color_fields_again)[0] = 0x80FFFF80u;
    }
    auto* radius_fields = &radii;
    float radius = 32.0f;
    radius_fields->fill(radius);
}
}
