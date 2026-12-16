// Initial speed transition (command slot 0): for 16 frames, add a decaying speed boost (5 to 0) to
// the velocity.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::advance_initial_speed_transition() {
    if (commands.at(0).timer.at_most(16)) {
        float remaining = 5.0f - commands.at(0).timer.fraction() * 5.0f / 16.0f;
        float length = remaining + speed;
        float direction = static_cast<float>(angle);
        polar(velocity, direction, length);
    } else {
        command_flags.words.low &= ~bullet_command_flag::initial_speed_transition;
        return 1;
    }
    commands.at(0).timer++;
    return 0;
}
}
