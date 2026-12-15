// Ribbon segment palette initialization and two forwarding helpers. The color
// temporary lives in its own scope; the radius is the 32.0f global.
#include "RibbonPolygonGroup.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
void RibbonSegment::initialize_ribbon_palette(std::uint32_t packed) {
    {
    auto* color_fields=&vertex_colors;
    PackedColor color(packed);
    color_fields->fill(color);
    }
    auto* radius_fields=&radii;
    float radius=32.0f;
    radius_fields->fill(radius);
}
}
