// Original full 827B polygon dynamics Boss. Authentic two C++20 dropped
// arrays, first vertex pointer, ordered index/Angle lifetimes and native ABI.
// Original array sizes are independently exposed by the native 0x45FFE0
// (62 floats) and 0x45FFF0 (61 Vector2) array-size accessors. The original
// two C++20 drop(1) ranges use their library iterator/cursor call chains.
#include "NativePolygonSegmentSlot.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Angle.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <ranges>
namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern GameRandom progress_random;
extern const float native_two, native_four, native_pi, native_fifty_nine;

void NativePolygonSegmentSlot::update_polygon_dynamics_45f670(float limit) {
    radius[0] = 0.0f;
    const float first_radius = radius[0];
    Vector2* const initial_point = &perimeter[0];
    polar2(*initial_point, 0.0f, first_radius);

    // Native std::views::drop(1) visits radii 1..61, with COMISS bounds.
    for (float& current_radius : radius | std::views::drop(1)) {
        current_radius += progress_random.signed_unit() * native_two;
        if (current_radius > limit + native_four) {
            current_radius = limit + native_four;
        } else if (current_radius < limit - native_four) {
            current_radius = limit - native_four;
        }
    }

    std::int32_t index = 1;
    Angle angle(0.0f);
    // This second native drop view visits vertices 1..60.
    for (Vector2& vertex : perimeter | std::views::drop(1)) {
        polar2(vertex,
              static_cast<float>(angle), radius[index]);
        angle += (native_pi * native_two) / native_fifty_nine;
        ++index;
    }
    // The original explicitly duplicates point 1 into the closure point 60.
    perimeter[60] = perimeter[1];
}
} // namespace th20
