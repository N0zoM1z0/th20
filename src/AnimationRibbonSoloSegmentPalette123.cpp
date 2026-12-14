// Probe the original solo 123B palette separately from the accepted
// three-segment ribbon 88B / polygon 120B palette implementations.
#include "NativeRibbonSoloGroup.hpp"
#include "EffectParameters.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
struct NativeRibbonColorFields { void forward_color_45dd20(const PackedColor*); };
struct NativeRibbonRadiusFields { void forward_radius_45dd00(const float*); };
extern const float native_polygon_radius32;
void NativeRibbonSegment::initialize_palette_45dbf0(std::uint32_t value) {
    auto* color_fields = reinterpret_cast<NativeRibbonColorFields*>(
        &color_cells_1e0);
    PackedColor color(value);
    color_fields->forward_color_45dd20(&color);
    {
        auto* color_fields_again = &color_cells_1e0;
        (*color_fields_again)[0] = 0x80FFFF80u;
    }
    auto* radius_fields = reinterpret_cast<NativeRibbonRadiusFields*>(
        &radius_2d0);
    float radius = native_polygon_radius32;
    radius_fields->forward_radius_45dd00(&radius);
}
}
