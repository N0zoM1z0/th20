// Whole native Bullet command-0 timed speed interpolation. The original
// 16-frame gating, Angle conversion, polar call and timer advance are retained.
#include "Bullet.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::advance_command0() {
    if (commands.at(0).timer.at_most(16)) {
        float remaining = 5.0f - commands.at(0).timer.fraction() * 5.0f / 16.0f;
        float length = remaining + speed;
        float direction = static_cast<float>(angle);
        polar(velocity, direction, length);
    } else {
        command_flags.words.low &= ~1u;
        return 1;
    }
    commands.at(0).timer++;
    return 0;
}
}
