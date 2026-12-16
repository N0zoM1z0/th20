#include "GameplayProtocol.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "BulletAimSelector.hpp"
#include "BulletStyle.hpp"
#include "Context.hpp"
#include "DebugAllocator.hpp"
#include "MotionMath.hpp"
#include "Player.hpp"
#include "ShotMetadata.hpp"
#include "SoundInf.hpp"

#include <cstring>
#include <memory>
#include <utility>

// The out-of-line move specialization is defined in
// ShotSharedPtrMoveLegacy.cpp, as for the Bullet emitter.
namespace std {
template <>
__declspec(noinline)
shared_ptr<EtamaArgInf>&& move<shared_ptr<EtamaArgInf>&>(shared_ptr<EtamaArgInf>&) noexcept;
}

namespace th20 {


void __fastcall set_animation_blend_normal(SprtInf*);
void __fastcall set_animation_blend_additive(SprtInf*);

// Line command interpreter (run_commands, LaserDataInf vtable slot +0x08).
// Its command cursor is separate from the 24 ExtendedCommand state records.
void LaserLineInf::run_commands() {
    for (;;) {
        if (command_index >= parameters.commands.size())
            return;
        BulletCommand* command = &parameters.commands[command_index];
        const std::uint32_t opcode = command->opcode;
        if (opcode == bullet_command::end)
            return;
        if (command->flags == 0 && active_commands != 0)
            return;

        switch (opcode) {
        case bullet_command::end:
            active_command_words.low |= bullet_command_flag::initial_speed_transition;
            commands.at(0).timer = 0;
            commands.at(0).velocity_or_target.z = 0.0f;
            break;
        case bullet_command::add_velocity:
            active_command_words.low |= bullet_command_flag::velocity_delta;
            commands.at(1).speed = command->float_r;
            commands.at(1).angle = select_bullet_aim(
                view_index, angle, position, command->float_s, command->float_m);
            commands.at(1).timer = 0;
            commands.at(1).duration_or_count = command->int_a_word;
            polar(commands.at(1).velocity_or_target, commands.at(1).angle,
                  commands.at(1).speed);
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case bullet_command::approach_target_speed:
            active_command_words.low |= bullet_command_flag::target_speed_delta;
            commands.at(10).speed = (command->float_r - speed) /
                static_cast<float>(command->int_a);
            commands.at(10).angle = select_bullet_aim(
                view_index, angle, position, command->float_s, command->float_m);
            commands.at(10).timer = 0;
            commands.at(10).duration_or_count = command->int_a_word;
            polar(commands.at(10).velocity_or_target, commands.at(10).angle,
                  commands.at(10).speed);
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case bullet_command::add_speed_and_angle:
            active_command_words.low |= bullet_command_flag::speed_angle_delta;
            commands.at(2).speed = command->float_r;
            commands.at(2).angle = command->float_s;
            commands.at(2).timer = 0;
            commands.at(2).duration_or_count = command->int_a_word;
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case bullet_command::repeat_speed_angle: {
            active_command_words.low |= bullet_command_flag::repeated_speed_angle;
            commands.at(3).angle = command->float_r;
            commands.at(3).speed = command->float_s > (-999.0f)
                ? command->float_s : speed;
            commands.at(3).timer = 0;
            commands.at(3).duration_or_count = command->int_a_word;
            commands.at(3).limit_or_mode = command->int_b_word;
            commands.at(3).counter_or_edges = 0;
            commands.at(3).mode_or_edges = command->int_c_word;
            break;
        }
        case bullet_command::reflect_boundary: {
            if (command->int_a > 0) {
                active_command_words.low |= bullet_command_flag::boundary_reflection;
                if (command->float_r >= 0.0f)
                    commands.at(4).speed = command->float_r;
                else
                    commands.at(4).speed = speed;
                --command->int_a;
                commands.at(4).limit_or_mode = command->int_a_word;
                commands.at(4).duration_or_count = 0;
                commands.at(4).counter_or_edges = command->int_b_word;
            }
            break;
        }
        case bullet_command::wrap_screen:
            active_command_words.low |= bullet_command_flag::screen_wrap;
            commands.at(6).timer = command->int_a;
            break;
        case bullet_command::timed_wait:
            if (command->int_a > 0) {
                active_command_words.low |= bullet_command_flag::timed_wait;
                commands.at(5).timer = command->int_a;
            } else {
                ++command_index;
                continue;
            }
            break;
        case bullet_command::set_edge_lifetime:
            offscreen_hold_timer = command->int_a;
            ++command_index;
            continue;
        case bullet_command::replace_style_or_script:
            context->bullet_controller()->file->bind_animation(
                &body_animation, type_to_script(command->int_a) + command->int_b);
            ++command_index;
            continue;
        case bullet_command::cancel_self:
            state = 3;
            break;
        case bullet_command::play_sound:
            process_sound.request_effect_at(command->int_a, position.x);
            ++command_index;
            continue;
        case bullet_command::spawn_shot: {
            DebugAllocator<ShotMetadata> allocator;
            auto metadata = std::allocate_shared<ShotMetadata>(allocator);
            ShotMetadata* shot = metadata.get();
            ShotParameters spawn;
            polar(spawn.position, angle, length);
            spawn.position += position;
            spawn.position.z = 0.0f;
            shot->spread_pattern = static_cast<std::int16_t>(command->int_a);
            shot->initial_command_index = command->int_b_word;
            spawn.count = static_cast<std::int16_t>(command->int_c);
            spawn.rows = static_cast<std::int16_t>(command->int_d);
            spawn.angle = (-9.9999e+05f) >= command->float_r
                ? angle
                : (command->float_r >= 9.9999e+05f
                    ? context->player()->direction_to(position) : command->float_r);
            spawn.angle_step = command->float_s;
            spawn.speed = (-9.9999e+05f) >= command->float_m
                ? speed : command->float_m;
            spawn.speed_step = command->float_n;
            ++command;
            ++command_index;
            spawn.type = command->int_a_word;
            spawn.color = command->int_b_word;
            const std::uint32_t erase_after = command->int_c_word;
            std::memcpy(shot->commands._Unchecked_begin(),
                        parameters.commands._Unchecked_begin(),
                        shot->commands.size() * sizeof(BulletCommand));
            context->bullet_controller()->fire(spawn, std::move(metadata));
            ++command_index;
            if (erase_after != 0) {
                erase(0, 0);
                continue;
            }
        }
            continue;
        case bullet_command::set_script_parameter:
            handle = command->int_a_word;
            ++command_index;
            continue;
        case bullet_command::repeat_from_index:
            if (command->int_b <= 0) {
                command_index = command->int_a_word;
            } else if (loop_counter == 0) {
                loop_counter = command->int_b_word;
                command_index = command->int_a_word;
            } else if (loop_counter == 1) {
                loop_counter = 0;
                break;
            } else {
                --loop_counter;
                command_index = command->int_a_word;
            }
            continue;
        case bullet_command::set_collision_cooldown:
            cancel_protection_frames = command->int_a_word;
            break;
        case bullet_command::set_blend_mode:
            if (command->int_a != 0) {
                set_animation_blend_additive(&body_animation);
            } else {
                set_animation_blend_normal(&body_animation);
            }
            ++command_index;
            continue;
        case bullet_command::set_graze_visual_suppression:
            active_command_fields.graze_tint_suppressed = command->int_a_word;
            break;
        }
        ++command_index;
    }
}

} // namespace th20
