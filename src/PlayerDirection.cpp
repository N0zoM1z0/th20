// Player position accessor (0x00460850) and direction to a target
// (0x004FF350).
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
