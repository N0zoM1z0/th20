#include "BulletEdgeLifetimeGeometry.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"

namespace th20 {
// The 0.01f epsilon is the game constant at 0x0056E1A0.

void normalize_vector2(Vector2& output, const Vector2& input) {
    float magnitude = scalar_math::square_root(input.x * input.x + input.y * input.y);
    if (geometry::absolute(magnitude) < 0.01f) {
        output = input;
    } else {
        output.x = input.x / magnitude;
        output.y = input.y / magnitude;
    }
}
} // namespace th20
