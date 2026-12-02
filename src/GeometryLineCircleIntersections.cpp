#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

namespace th20::geometry {

int line_circle_intersections(float& entry, float& exit,
                              const Vector3& origin, float direction,
                              const Vector3& center, float radius) {
    Vector3 offset = center;
    offset -= origin;
    rotate_xy(offset, offset, -direction);
    if (absolute(offset.y) > radius || offset.x < -radius ||
        (offset.x < 0.0f && squared_norm_xy(offset) > radius * radius)) {
        entry = 0.0f;
        exit = 0.0f;
        return 0;
    }
    float ratio = offset.y / radius;
    float root = scalar_math::square_root(1.0f - ratio * ratio);
    float half_chord = radius * root;
    entry = offset.x - half_chord;
    exit = offset.x + half_chord;
    return 1;
}

} // namespace th20::geometry
