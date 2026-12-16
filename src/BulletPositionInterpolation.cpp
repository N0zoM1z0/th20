// Position interpolation (command slot 8): interpolate the position toward a target, then resume
// moving at the configured speed.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
namespace th20 {
std::int32_t Bullet::advance_position_interpolation() {
    if (commands.at(8).timer.at_least(commands.at(8).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::position_interpolation;
        position = commands.at(8).velocity_or_target;
        speed = commands.at(8).speed;
        polar(velocity, static_cast<float>(angle), speed);
        velocity.z = 0.0f;
        return 1;
    } else {
        if (commands.at(8).timer.equals(0)) {
            position_interpolation.set_start(position);
        }
        FVector old_position = position;
        velocity = position_interpolation.sample() - old_position;
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y, velocity.x);
        }
        velocity.z = 0.0f;
    }
    commands.at(8).timer++;
    return 0;
}
}
