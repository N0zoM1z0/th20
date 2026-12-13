// Original polygon segment outline submission. The maintained typed arrays
// preserve the native point/color ranges; the native 104-byte register
// lifetime is still nonexact (102-byte candidate).
#include "NativePolygonSegmentSlot.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <cstdint>
namespace th20 {
extern const float native_sixteen;

void NativePolygonSegmentSlot::draw_polygon_outline_45faa0(const Vector2* center) {
    auto* const color_array = &colors;
    const PackedColor* const color_data = &(*color_array)[1];
    const Vector2* const points = &perimeter.data()[1];
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_polygon_outline_43d370(
        60,center,points,reinterpret_cast<const std::uint32_t*>(color_data),native_sixteen,1);
}
} // namespace th20
