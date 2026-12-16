// Polygon segment dynamics over two C++20 drop(1) ranges. The array sizes
// (62 radii, 61 Vector2 vertices) match the size accessors at 0x0045FFE0
// and 0x0045FFF0.
#include "FloatConstants.hpp"
#include "PolygonSegment.hpp"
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

void PolygonSegment::update_polygon_dynamics(float limit) {
    radius[0] = 0.0f;
    const float first_radius = radius[0];
    Vector2* const initial_point = &perimeter[0];
    polar2(*initial_point, 0.0f, first_radius);

    // drop(1) visits radii 1..61; the bounds use COMISS.
    for (float& current_radius : radius | std::views::drop(1)) {
        current_radius += progress_random.signed_unit() * constants::two;
        if (current_radius > limit + constants::four) {
            current_radius = limit + constants::four;
        } else if (current_radius < limit - constants::four) {
            current_radius = limit - constants::four;
        }
    }

    std::int32_t index = 1;
    Angle angle(0.0f);
    // This second drop view visits vertices 1..60.
    for (Vector2& vertex : perimeter | std::views::drop(1)) {
        polar2(vertex,
              static_cast<float>(angle), radius[index]);
        angle += (constants::pi * constants::two) / constants::fifty_nine;
        ++index;
    }
    // Point 1 is explicitly duplicated into the closure point 60.
    perimeter[60] = perimeter[1];
}
} // namespace th20
