// Complete 76B original ribbon segment LINESTRIP caller at 0x0045EAC0.
// Real Vector3 packed-color stream +0x1E0 and offset-zero Motion base.
#include "NativeRibbonPolygonGroup.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
void NativeRibbonSegment::draw_ribbon_45eac0(const Vector3* position) {
    auto* const color_array = &color_cells_1e0;
    const std::uint32_t* const colors = &(*color_array)[0].value;
    const Vector2* const points = perimeter_00._Unchecked_begin();
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        60, reinterpret_cast<const Vector2*>(position), points,
        colors);
}
} // namespace th20
