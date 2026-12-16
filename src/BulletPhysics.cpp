// Per-frame bullet physics: time scaling, active commands and the
// four-state dispatch.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ClockScalar.hpp"
#include "BulletWrapBounds.hpp"
#include "MotionMath.hpp"

namespace th20 {


std::int32_t Bullet::update_physics() {
    flags.bits |= bullet_flag::physics_updated;
    lifetime_timer++;
    if (((flags.bits >> bullet_flag::deactivate_on_update_bit) & 1u) != 0) {
        deactivate();
        return -1;
    }
    const float previous_clock = static_cast<float>(default_timer_clock);
    if (state != bullet_state::spawning && state != bullet_state::hit && state != bullet_state::cancelled && !((flags.bits >> bullet_flag::frozen_bit) & 1u)) {
        default_timer_clock.set(time_scale.fraction() * secondary_time_scale.fraction());
    }
    if (((command_flags.words.low >> bullet_command_flag::scale_interpolation_bit) & 1u) != 0) {
        scale = scale_interpolation.sample();
        if (scale_interpolation.duration_value() == 0) {
            command_flags.words.low &= ~bullet_command_flag::scale_interpolation;
            if (scale == 1.0f) flags.bits &= ~bullet_flag::scaled_collision;
        }
    }
    switch (state) {
    case bullet_state::spawning:
        position += velocity / 2.0f;
reset_command_timers:
        time_scale = 1.0f;
        secondary_time_scale = 1.0f;
        default_timer_clock.set(1.0f);
        if (animation->variables().int_var0 == 0) break;
        state = bullet_state::active;
        [[fallthrough]];
    case bullet_state::active: {
        std::int32_t completed;
command_loop:
        if (!((command_flags.words.low >> bullet_command_flag::freeze_wait_bit) & 1u)) {
            run_extended_commands();
            if (state == bullet_state::spawning) goto reset_command_timers;
        }
        completed=0;
        if (command_flags.words.low & bullet_command_flag::initial_speed_transition) completed += advance_initial_speed_transition();
        if ((command_flags.words.low >> bullet_command_flag::velocity_delta_bit) & 1u) completed += advance_velocity_delta();
        if ((command_flags.words.low >> bullet_command_flag::target_speed_delta_bit) & 1u) completed += advance_target_speed_delta();
        if ((command_flags.words.low >> bullet_command_flag::speed_angle_delta_bit) & 1u) completed += advance_speed_angle_delta();
        if ((command_flags.words.low >> bullet_command_flag::repeated_speed_angle_bit) & 1u) completed += advance_repeated_speed_angle();
        if ((command_flags.words.low >> bullet_command_flag::boundary_reflection_bit) & 1u) completed += handle_boundary();
        if ((command_flags.words.low >> bullet_command_flag::homing_velocity_bit) & 1u) completed += advance_homing_velocity();
        if ((command_flags.words.low >> bullet_command_flag::position_interpolation_bit) & 1u) completed += advance_position_interpolation();
        if ((command_flags.words.low >> bullet_command_flag::translation_bit) & 1u) completed += advance_translation();
        if ((command_flags.words.low >> bullet_command_flag::edge_lifetime_bit) & 1u) completed += advance_edge_lifetime();
        if ((command_flags.words.low >> bullet_command_flag::timed_wait_bit) & 1u) {
            if (commands.at(5).timer.at_most(0)) {
                command_flags.words.low &= ~bullet_command_flag::timed_wait;
                ++completed;
            } else {
                commands.at(5).timer--;
            }
        }
        if ((command_flags.words.low >> bullet_command_flag::freeze_wait_bit) & 1u) {
            if (commands.at(13).timer.at_most(0)) {
                command_flags.words.low &= ~bullet_command_flag::freeze_wait;
                flags.bits &= ~bullet_flag::frozen;
                ++completed;
                goto command_loop;
            } else {
                flags.bits |= bullet_flag::frozen;
                commands.at(13).timer--;
            }
        }
        if (completed != 0) goto command_loop;
        if (!((flags.bits >> bullet_flag::frozen_bit) & 1u)) {
            position += velocity * static_cast<float>(default_timer_clock);
        }
        break;
    }
    case bullet_state::hit:
        time_scale = 1.0f;
        secondary_time_scale = 1.0f;
        default_timer_clock.set(1.0f);
        position += (velocity * static_cast<float>(default_timer_clock)) / 2.0f;
        break;
    case bullet_state::cancelled:
        time_scale = 1.0f;
        secondary_time_scale = 1.0f;
        default_timer_clock.set(1.0f);
        break;
    }
after_motion:
    if (animation->sprite_data() != nullptr) {
        if (((command_flags.words.low >> bullet_command_flag::screen_wrap_bit) & 1u) != 0) wrap_screen();
        if (!((command_flags.words.low >> bullet_command_flag::edge_lifetime_bit) & 1u) && static_cast<std::int32_t>(command_index) < 1) {
            float height = animation->sprite_data()->height * scale;
            float width = animation->sprite_data()->width * scale;
            if (bullet_wrap_outside_with_floor(position,width,height)) {
                deactivate();
                default_timer_clock.set(previous_clock);
                return -1;
            }
        }
    }
    if (collision_cooldown != 0) --collision_cooldown;
    if (static_cast<std::int32_t>(command_index) > 0) --command_index;
    if (!((flags.bits >> bullet_flag::frozen_bit) & 1u) && animation->update() != 0) {
        deactivate();
        default_timer_clock.set(previous_clock);
        return -1;
    }
    default_timer_clock.set(previous_clock);
    return 0;
}
} // namespace th20
