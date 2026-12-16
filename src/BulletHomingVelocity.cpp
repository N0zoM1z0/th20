// Homing velocity (command slot 7): steer the velocity toward the player each frame.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Player.hpp"
#include "ClockScalar.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "BulletVelocityMagnitude.hpp"
namespace th20 {
std::int32_t Bullet::advance_homing_velocity() {
    if (commands.at(7).timer.at_least(commands.at(7).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::homing_velocity;
        return 1;
    } else {
        float relative_direction = context->player()->direction_to(position);
        float offset = commands.at(7).angle;
        float target_direction = add_angles(offset,relative_direction);
        FVector target_velocity;
        polar(target_velocity,target_direction,commands.at(7).speed);
        velocity += (target_velocity - velocity) * commands.at(7).velocity_or_target.x;
        velocity.z = 0.0f;
        speed = bullet_velocity_magnitude(velocity);
        angle = vector_direction(velocity);
    }
    commands.at(7).timer++;
    return 0;
}
}
