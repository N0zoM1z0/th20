// Velocity delta and target speed delta (command slots 1 and 10): accelerate
// the velocity and update speed and direction from it. Both share the XY velocity magnitude helper.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "ClockScalar.hpp"
#include "ScalarMath.hpp"
#include "BulletVelocityMagnitude.hpp"

namespace th20 {
std::int32_t Bullet::advance_velocity_delta() {
    if (commands.at(1).timer.at_least(commands.at(1).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::velocity_delta;
        return 1;
    } else {
        float delta_speed = commands.at(1).speed * static_cast<float>(default_timer_clock);
        float prior_speed = speed;
        speed = prior_speed + delta_speed;
        velocity += commands.at(1).velocity_or_target * static_cast<float>(default_timer_clock);
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y,velocity.x);
            speed = bullet_velocity_magnitude(velocity);
        }
    }
    commands.at(1).timer++;
    return 0;
}

std::int32_t Bullet::advance_target_speed_delta() {
    if (commands.at(10).timer.at_least(commands.at(10).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::target_speed_delta;
        return 1;
    } else {
        float delta_speed = commands.at(10).speed * static_cast<float>(default_timer_clock);
        float prior_speed = speed;
        speed = prior_speed + delta_speed;
        velocity += commands.at(10).velocity_or_target * static_cast<float>(default_timer_clock);
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y,velocity.x);
            speed = bullet_velocity_magnitude(velocity);
        }
    }
    commands.at(10).timer++;
    return 0;
}
} // namespace th20
