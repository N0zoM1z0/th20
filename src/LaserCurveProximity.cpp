#include "LaserCurveInf.hpp"
#include "LaserLineInf.hpp"
#include "LaserInfiniteInf.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_screen_half_2_56c8d0;

// These three virtual overrides share one native folded implementation.
#define TH20_DEFINE_LINEAR_PROXIMITY(Family) \
std::int32_t Family::proximity(const Vector3& point, float radius) { \
    Vector3 lower; \
    Vector3 upper; \
    lower = point - position; \
    rotate_xy(upper, lower, -angle); \
    lower.x = upper.x - radius; \
    lower.y = upper.y - radius; \
    upper.x += radius; \
    upper.y += radius; \
    if (lower.x > field_74 || lower.y > speed / native_screen_half_2_56c8d0 || \
        upper.x < 0.0f || upper.y < -speed / native_screen_half_2_56c8d0) \
        return 0; \
    return 2; \
}

TH20_DEFINE_LINEAR_PROXIMITY(LaserCurveInf)
TH20_DEFINE_LINEAR_PROXIMITY(LaserLineInf)
TH20_DEFINE_LINEAR_PROXIMITY(LaserInfiniteInf)
#undef TH20_DEFINE_LINEAR_PROXIMITY

} // namespace th20
