// Full native Player position view at 0x460850 (19B) and 157-byte
// direction-to-target at 0x4FF350. Constants are three independently
// identified original PE floating objects: zero, pi, and two. Their
// original variable names are inferred and no definitions are fabricated.
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "ScalarMath.hpp"
namespace th20 {
} // namespace th20

using namespace th20;

FVector& PlayerInf::position_ref() { return position; }

float PlayerInf::direction_to(const FVector& target) {
    const float dx=position_ref().x-target.x;
    const float dy=position_ref().y-target.y;
    if (dy==constants::zero && dx==constants::zero)
        return constants::pi/constants::two;
    return scalar_math::arctangent(dy,dx);
}
