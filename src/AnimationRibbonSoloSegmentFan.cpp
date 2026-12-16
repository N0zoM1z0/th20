// Single-segment ribbon TRIANGLEFAN draw: a 60-vertex fan using the packed
// vertex_colors and the perimeter points.
#include "RibbonSoloGroup.hpp"
#include "SprtCtrlInf.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
void RibbonSegment::draw_fan(const FVector* position) {
    auto* const color_array = &vertex_colors;
    const std::uint32_t* const colors = &(*color_array)[0].value;
    const Vector2* const points = perimeter._Unchecked_begin();
    current_animation_pool->draw_vertex_fan(
        60, reinterpret_cast<const Vector2*>(position), points,
        colors);
}
} // namespace th20
