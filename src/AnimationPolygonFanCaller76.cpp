// Original 76-byte polygon segment fan submission with the actual arrays.
#include "NativePolygonSegmentSlot.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <cstdint>
namespace th20 {
void NativePolygonSegmentSlot::draw_polygon_fan_45fb10(const Vector2* center) {
    auto* const color_array = &colors;
    const PackedColor* const color_data = &(*color_array)[0];
    const Vector2* const points = perimeter.data();
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_fan_43cb70(
        61,center,points,reinterpret_cast<const std::uint32_t*>(color_data));
}
}
