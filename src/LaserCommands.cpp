// LaserDataInf extended-command steppers. They follow the same timer-gated pattern
// as the Bullet commands: command 1 and 10 accelerate the velocity vector,
// command 2 turns and accelerates, command 3 performs counted turns.
#include "GameplayProtocol.hpp"
#include "Angle.hpp"
#include "ClockScalar.hpp"
#include "LaserCurveInf.hpp"
#include "LaserLineInf.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "SoundInf.hpp"
#include "Player.hpp"
#include "BulletVelocityMagnitude.hpp"

namespace th20 {


LaserExtendedCommands::LaserExtendedCommands() noexcept {}

ExtendedCommand& LaserExtendedCommands::at(std::int32_t index) {
    return slots[index];
}

std::int32_t LaserDataInf::advance_velocity_delta() { return 0; }
std::int32_t LaserDataInf::advance_target_speed_delta() { return 0; }
std::int32_t LaserDataInf::advance_speed_angle_delta() { return 0; }
std::int32_t LaserDataInf::advance_repeated_speed_angle() { return 0; }
std::int32_t LaserDataInf::advance_initial_speed_transition() { return 0; }
std::int32_t LaserDataInf::advance_repeated_speed_angle_fixed() { return 0; }
std::int32_t LaserDataInf::advance_repeated_speed_angle_aimed() { return 0; }
std::int32_t LaserDataInf::reflect_at_bounds() { return 0; }
std::int32_t LaserDataInf::wrap_screen() { return 0; }
std::int32_t LaserDataInf::unused_command_stepper() { return 0; }
LaserDataInf* LaserDataInf::clone() { return nullptr; }

std::int32_t LaserLineInf::advance_velocity_delta() {
    if (commands.at(1).timer.at_least(commands.at(1).duration_or_count)) {
        active_command_words.low &= ~bullet_command_flag::velocity_delta;
        return 1;
    } else {
        float delta_speed = commands.at(1).speed * static_cast<float>(default_timer_clock);
        float prior_speed = speed;
        speed = prior_speed + delta_speed;
        velocity += commands.at(1).velocity_or_target * static_cast<float>(default_timer_clock);
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y, velocity.x);
        }
    }
    commands.at(1).timer++;
    return 0;
}

// The Curve body is identical and folds with the Line body at 0x004D58D0.
std::int32_t LaserCurveInf::advance_velocity_delta() {
    if (commands.at(1).timer.at_least(commands.at(1).duration_or_count)) {
        active_command_words.low &= ~bullet_command_flag::velocity_delta;
        return 1;
    } else {
        float delta_speed = commands.at(1).speed * static_cast<float>(default_timer_clock);
        float prior_speed = speed;
        speed = prior_speed + delta_speed;
        velocity += commands.at(1).velocity_or_target * static_cast<float>(default_timer_clock);
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y, velocity.x);
        }
    }
    commands.at(1).timer++;
    return 0;
}

std::int32_t LaserLineInf::advance_target_speed_delta() {
    if (commands.at(10).timer.at_least(commands.at(10).duration_or_count)) {
        active_command_words.low &= ~bullet_command_flag::target_speed_delta;
        return 1;
    } else {
        float delta_speed = commands.at(10).speed * static_cast<float>(default_timer_clock);
        float prior_speed = speed;
        speed = prior_speed + delta_speed;
        velocity += commands.at(10).velocity_or_target * static_cast<float>(default_timer_clock);
        float abs_x = scalar_math::absolute(velocity.x);
        if (abs_x > 0.0001f ||
            scalar_math::absolute(velocity.y) > 0.0001f) {
            angle = scalar_math::arctangent(velocity.y, velocity.x);
        }
    }
    commands.at(10).timer++;
    return 0;
}

std::int32_t LaserCurveInf::advance_speed_angle_delta() {
    if (commands.at(2).timer.at_least(commands.at(2).duration_or_count)) {
        active_command_words.low &= ~bullet_command_flag::speed_angle_delta;
        return 1;
    } else {
        float a_delta = commands.at(2).angle * static_cast<float>(default_timer_clock);
        float prior_angle = angle;
        angle = add_angles(prior_angle, a_delta);
        float speed_delta = commands.at(2).speed * static_cast<float>(default_timer_clock);
        float old_speed = speed;
        speed = old_speed + speed_delta;
        polar(velocity, angle, speed);
    }
    commands.at(2).timer++;
    return 0;
}

std::int32_t LaserLineInf::advance_repeated_speed_angle() {
    float new_speed;
    if (commands.at(3).timer.at_least(commands.at(3).duration_or_count)) {
        if (parameters.motion_sound >= 0) process_sound.request_effect(parameters.motion_sound, 0);
        ++commands.at(3).counter_or_edges;
        float a_delta = commands.at(3).angle;
        float prior_angle = angle;
        angle = prior_angle + a_delta;
        speed = commands.at(3).speed;
        new_speed = speed;
        commands.at(3).timer = 0;
        if (static_cast<std::int32_t>(commands.at(3).counter_or_edges) >=
            static_cast<std::int32_t>(commands.at(3).limit_or_mode)) {
            polar(velocity, angle, new_speed);
            active_command_words.low &= ~bullet_command_flag::repeated_speed_angle;
            return 1;
        }
    } else {
        new_speed = speed - (speed * commands.at(3).timer.fraction()) /
                    static_cast<float>(static_cast<std::int32_t>(commands.at(3).duration_or_count));
    }
    polar(velocity, angle, new_speed);
    commands.at(3).timer++;
    return 0;
}

std::int32_t LaserCurveInf::advance_repeated_speed_angle() {
    float new_speed;
    if (commands.at(3).timer.at_least(commands.at(3).duration_or_count)) {
        if (parameters.motion_sound >= 0) process_sound.request_effect(parameters.motion_sound, 0);
        ++commands.at(3).counter_or_edges;
        float a_delta = commands.at(3).angle;
        float prior_angle = angle;
        angle = prior_angle + a_delta;
        speed = commands.at(3).speed;
        new_speed = speed;
        commands.at(3).timer = 0;
        if (static_cast<std::int32_t>(commands.at(3).counter_or_edges) >=
            static_cast<std::int32_t>(commands.at(3).limit_or_mode)) {
            polar(velocity, angle, new_speed);
            active_command_words.low &= ~bullet_command_flag::repeated_speed_angle;
            return 1;
        }
    } else {
        new_speed = speed - (speed * commands.at(3).timer.fraction()) /
                    static_cast<float>(static_cast<std::int32_t>(commands.at(3).duration_or_count));
    }
    polar(velocity, angle, new_speed);
    commands.at(3).timer++;
    return 0;
}

std::int32_t LaserCurveInf::advance_homing_velocity() {
    if (commands.at(7).timer.at_least(commands.at(7).duration_or_count)) {
        active_command_words.low &= ~bullet_command_flag::homing_velocity;
        return 1;
    } else {
        position = point_data[0].position;
        float relative_direction = context->player()->direction_to(position);
        float offset = commands.at(7).angle;
        float target_direction = add_angles(offset, relative_direction);
        FVector target_velocity;
        polar(target_velocity, target_direction, commands.at(7).speed);
        velocity += (target_velocity - velocity) * commands.at(7).velocity_or_target.x;
        velocity.z = 0.0f;
        speed = bullet_velocity_magnitude(velocity);
        angle = vector_direction(velocity);
    }
    commands.at(7).timer++;
    return 0;
}

std::int32_t LaserCurveInf::advance_edge_lifetime() {
    commands.at(11).timer--;
    if (commands.at(11).timer.at_most(0)) {
        active_command_words.low &= ~bullet_command_flag::edge_lifetime;
        return 1;
    }
    return 0;
}

} // namespace th20
