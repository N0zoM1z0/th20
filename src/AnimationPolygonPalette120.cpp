// Original 120B/39-x86 palette method and two 31B tag forwarding helpers.
// They are a distinct original source compilation profile: /GS without /sdl
// emits the original no-cookie method. Three whole PE strict proofs required.
#include "NativePolygonSegmentSlot.hpp"
#include "EffectParameters.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
extern const float native_polygon_radius32;
void NativePolygonSegmentSlot::initialize_palette_45fc90(std::uint32_t value) {
    auto* color_fields = &colors;
    PackedColor color(value);
    color_fields->fill(color);
    {
        auto* color_fields_again = &colors;
        (*color_fields_again)[0] = 0u;
    }
    auto* radius_fields = &radius;
    float initial_radius = native_polygon_radius32;
    radius_fields->fill(initial_radius);
}

} // namespace th20
