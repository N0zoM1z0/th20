// Full native Player position view at 0x460850 (19B) and 157-byte
// direction-to-target at 0x4FF350. Constants are three independently
// identified original PE floating objects: zero, pi, and two. Their
// original variable names are inferred and no definitions are fabricated.
#include "Player.hpp"
#include "ScalarMath.hpp"
namespace th20 {
extern const float native_zero_56e0e8;
extern const float native_pi;
extern const float native_two;
} // namespace th20

using namespace th20;

Vector3& PlayerInf::position_ref() { return position; }

float PlayerInf::direction_to(const Vector3& target) {
    const float dx=position_ref().x-target.x;
    const float dy=position_ref().y-target.y;
    if (dy==native_zero_56e0e8 && dx==native_zero_56e0e8)
        return native_pi/native_two;
    return scalar_math::arctangent(dy,dx);
}
