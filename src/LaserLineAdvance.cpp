#include "GameplayProtocol.hpp"
#include "LaserLineInf.hpp"
#include "BulletScreenBounds.hpp"
#include "ClockScalar.hpp"
#include "MotionMath.hpp"

namespace th20 {


std::int32_t LaserLineInf::advance() {
    if (((flags >> 5) & 1u) != 0)
        return 0;
    flags |= 0x20;
    flags &= ~0x40u;
    std::int32_t transitions;
retry_commands:
    run_commands();
    if (active_commands != 0) {
        transitions = 0;
        if ((active_command_words.low & 1u) != 0)
            transitions += advance_initial_speed_transition();
        if (((active_command_words.low >> 2) & 1u) != 0)
            transitions += advance_velocity_delta();
        if (((active_command_words.low >> 21) & 1u) != 0)
            transitions += advance_target_speed_delta();
        if (((active_command_words.low >> 3) & 1u) != 0)
            transitions += advance_speed_angle_delta();
        if (((active_command_words.low >> 4) & 1u) != 0) {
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
        if (((active_command_words.low >> 6) & 1u) != 0)
            transitions += reflect_at_bounds();
        if (((active_command_words.low >> 12) & 1u) != 0)
            transitions += wrap_screen();
        if (((active_command_words.low >> 30) & 1u) != 0) {
            if (commands.at(5).timer.at_most(0)) {
                active_command_words.low &= ~0x40000000u;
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

    if (parameters.length > length) {
        length += speed * static_cast<float>(default_timer_clock) * frame_time_scale * time_scale;
        if (length > parameters.length)
            length = parameters.length;
    } else {
        start_offset += speed * static_cast<float>(default_timer_clock) * frame_time_scale * time_scale;
        position += velocity * static_cast<float>(default_timer_clock) * frame_time_scale * time_scale;
        if (parameters.length_limit > 0.0f && start_offset + length > parameters.length_limit) {
            parameters.length = length = parameters.length_limit - start_offset;
            if (0.0f >= length)
                return 1;
        }
    }
    if (offscreen_grace_timer.at_most(0) && offscreen_hold_timer.at_most(0)) {
        FVector end;
        polar(end, angle, length);
        end += position;
        if (bullet_position_outside_screen(position, width, width) != 0 &&
            bullet_position_outside_screen(end, width, width) != 0)
            return 1;
    } else {
        if (offscreen_grace_timer.greater_than(0))
            offscreen_grace_timer--;
        if (offscreen_hold_timer.greater_than(0))
            offscreen_hold_timer--;
    }
    return 0;
}

} // namespace th20
