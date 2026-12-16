// Speed and angle delta (command slot 2): clock-gated speed and angle
// changes, angle normalization and polar motion until the timer ends.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "ClockScalar.hpp"
#include "Angle.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::advance_speed_angle_delta() {
    if (commands.at(2).timer.at_least(commands.at(2).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::speed_angle_delta;
        return 1;
    } else {
        float a_delta = commands.at(2).angle * static_cast<float>(default_timer_clock);
        float prior_angle = static_cast<float>(angle);
        angle = add_angles(prior_angle,a_delta);
        float speed_delta = commands.at(2).speed * static_cast<float>(default_timer_clock);
        float old_speed = speed;
        speed = old_speed + speed_delta;
        float new_speed = speed;
        float new_angle = static_cast<float>(angle);
        polar(velocity,new_angle,new_speed);
    }
    commands.at(2).timer++;
    return 0;
}
}
