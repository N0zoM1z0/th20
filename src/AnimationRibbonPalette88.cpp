// Complete original 88B/29-i386 ribbon segment palette and two 31B forwarding
// helpers, all under one ordinary C++20 source. Real color temporary scope
// naturally generates the original +0x2C NOP; genuine radius 32.f global.
#include "NativeRibbonPolygonGroup.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const float native_polygon_radius32;
void NativeRibbonSegment::initialize_palette_45ec10(std::uint32_t packed) {
    {
    auto* color_fields=&color_cells_1e0;
    PackedColor color(packed);
    color_fields->fill(color);
    }
    auto* radius_fields=&radius_2d0;
    float radius=native_polygon_radius32;
    radius_fields->fill(radius);
}
}
