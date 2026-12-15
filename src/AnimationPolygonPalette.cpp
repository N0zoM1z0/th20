// Polygon segment palette initialization and two tag forwarding helpers.
// Compiled with /GS but without /sdl, so the method has no stack cookie.
#include "PolygonSegment.hpp"
#include "EffectParameters.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
void PolygonSegment::initialize_palette(std::uint32_t value) {
    auto* color_fields = &colors;
    PackedColor color(value);
    color_fields->fill(color);
    {
        auto* color_fields_again = &colors;
        (*color_fields_again)[0] = 0u;
    }
    auto* radius_fields = &radius;
    float initial_radius = 32.0f;
    radius_fields->fill(initial_radius);
}

} // namespace th20
