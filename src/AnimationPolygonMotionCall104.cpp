// Original polygon segment outline submission. Both array addresses are
// formed inside the call: MSVC evaluates the outline arguments right to left,
// holding the scaled point index in ESI across Vector2 array data().
#include "NativePolygonSegmentSlot.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <cstdint>
namespace th20 {

void NativePolygonSegmentSlot::draw_polygon_outline_45faa0(const Vector2* center) {
    auto* const color_array = &colors;
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_polygon_outline_43d370(
        60, center, &perimeter.data()[1],
        reinterpret_cast<const std::uint32_t*>(&(*color_array)[1]), 16.0f, 1);
}
} // namespace th20
