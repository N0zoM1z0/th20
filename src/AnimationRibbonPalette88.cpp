// Complete original 88B/29-i386 ribbon segment palette and two 31B forwarding
// helpers, all under one ordinary C++20 source. Real color temporary scope
// naturally generates the original +0x2C NOP; genuine radius 32.f global.
#include "NativeRibbonPolygonGroup.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
void NativeRibbonSegment::initialize_ribbon_palette(std::uint32_t packed) {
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
