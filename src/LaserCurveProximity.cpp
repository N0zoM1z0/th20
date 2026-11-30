#include "LaserCurveInf.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_screen_half_2_56c8d0;

std::int32_t LaserCurveInf::proximity(const Vector3& point, float radius) {
    Vector3 lower;
    Vector3 upper;
    lower = point - position;
    rotate_xy(upper, lower, -angle);
    lower.x = upper.x - radius;
    lower.y = upper.y - radius;
    upper.x += radius;
    upper.y += radius;
    if (lower.x > field_74 || lower.y > speed / native_screen_half_2_56c8d0 ||
        upper.x < 0.0f || upper.y < -speed / native_screen_half_2_56c8d0)
        return 0;
    return 2;
}

} // namespace th20
