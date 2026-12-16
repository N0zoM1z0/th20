#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "BulletScreenBounds.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const FVector curve_laser_zero_velocity;

std::int32_t LaserCurveInf::advance() {
    if (((flags >> laser_flag::advanced_this_frame_bit) & 1u) != 0)
        return 0;
    flags |= laser_flag::advanced_this_frame;
    flags &= ~laser_flag::hit_records_built;
    std::int32_t transitions;
retry_commands:
    run_commands();
    if (active_commands != 0) {
        transitions = 0;
        if ((active_command_words.low & bullet_command_flag::initial_speed_transition) != 0)
            transitions += advance_initial_speed_transition();
        if (((active_command_words.low >> bullet_command_flag::velocity_delta_bit) & 1u) != 0)
            transitions += advance_velocity_delta();
        if (((active_command_words.low >> bullet_command_flag::speed_angle_delta_bit) & 1u) != 0)
            transitions += advance_speed_angle_delta();
        if (((active_command_words.low >> bullet_command_flag::repeated_speed_angle_bit) & 1u) != 0) {
            switch (commands.at(3).mode_or_edges) {
            case bullet_aim_mode::relative_to_heading:
                transitions += advance_repeated_speed_angle();
                break;
            case bullet_aim_mode::absolute_selected:
                transitions += advance_repeated_speed_angle_fixed();
                break;
            case bullet_aim_mode::relative_to_player:
                transitions += advance_repeated_speed_angle_aimed();
                break;
            }
        }
        if (((active_command_words.low >> bullet_command_flag::boundary_reflection_bit) & 1u) != 0)
            transitions += reflect_at_bounds();
        if (((active_command_words.low >> bullet_command_flag::screen_wrap_bit) & 1u) != 0)
            transitions += wrap_screen();
        if (((active_command_words.low >> bullet_command_flag::homing_velocity_bit) & 1u) != 0)
            transitions += advance_homing_velocity();
        if (((active_command_words.low >> bullet_command_flag::edge_lifetime_bit) & 1u) != 0)
            transitions += advance_edge_lifetime();
        if (((active_command_words.low >> bullet_command_flag::timed_wait_bit) & 1u) != 0) {
            if (commands.at(5).timer.at_most(0)) {
                active_command_words.low &= ~bullet_command_flag::timed_wait;
                ++transitions;
            } else {
                commands.at(5).timer--;
            }
        }
        if (cancel_protection_frames != 0)
            --cancel_protection_frames;
        if (transitions != 0)
            goto retry_commands;
    }

    LaserCurveVtxInf* points = point_data;
    if (trail_mode == laser_trail_mode::path_samples) {
        if (((flags >> laser_flag::path_frozen_bit) & 1u) == 0) {
            std::int32_t step = 0;
            for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
                if (path_time.fraction() - static_cast<float>(index) >= 0.0f) {
                    path_state.evaluate_at(points[index].position, points[index].speed,
                        points[index].direction, points[index - 1].position,
                        points[index - 1].speed, points[index - 1].direction,
                        path_time.fraction() - static_cast<float>(index), step);
                    step = 1;
                } else {
                    points[index].position = parameters.position;
                    points[index].velocity = curve_laser_zero_velocity;
                    points[index].direction = parameters.angle;
                    points[index].speed = parameters.speed;
                }
            }
        }
    } else {
        for (std::int32_t index = static_cast<std::int32_t>(parameters.count) - 1; index > 0; --index)
            point_data[index] = point_data[index - 1];
        point_data[0].speed = speed;
        point_data[0].velocity = velocity;
        point_data[0].position += velocity;
        point_data[0].direction = angle;
    }

    points = point_data;
    if (offscreen_grace_timer.at_most(0) && ((active_command_words.low >> bullet_command_flag::edge_lifetime_bit) & 1u) == 0) {
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
            FVector offset;
            polar(offset, angle, length);
            offset += position;
            if (bullet_position_outside_screen(points->position, width, width) == 0)
                goto visible;
            ++points;
        }
        return 1;
    } else {
        offscreen_grace_timer--;
    }
visible:
    return 0;
}

} // namespace th20
