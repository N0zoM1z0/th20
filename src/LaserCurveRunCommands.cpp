#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "BulletStyle.hpp"
#include "Context.hpp"
#include "DebugAllocator.hpp"
#include "LaserCurveInf.hpp"
#include "MotionMath.hpp"
#include "Player.hpp"
#include "ShotMetadata.hpp"
#include "ShotMetadataMove.hpp"
#include "SoundInf.hpp"
#include <cstdint>
#include <cstring>
#include <memory>
#include <utility>

namespace th20 {


void __fastcall set_animation_flag_byte_01_zero(SprtInf*);
void __fastcall set_animation_flag_byte_01_one(SprtInf*);

void LaserCurveInf::run_commands() {
    for (;;) {
        if (command_index >= parameters.commands.size())
            return;
        if (static_cast<std::int32_t>(command_index) >= 24)
            return;

        BulletCommand* command = &parameters.commands[command_index];
        const std::uint32_t opcode = command->opcode;
        if (opcode == 0)
            return;
        if ((command->flags == 0 && active_commands != 0) ||
            (active_commands & (std::uint64_t{1} << command->opcode)) != 0)
            return;

        switch (opcode) {
        case 0:
            active_command_words.low |= 1;
            commands.at(0).timer = 0;
            commands.at(0).velocity_or_target.z = 0.0f;
            break;

        case 2: {
            CurveEquationInf* path = append_path_node(
                static_cast<float>(command->int_b));
            path->equation = 1;

            path->previous->evaluate(path->origin, path->initial_speed,
                                     path->start_angle.reference(), path->previous->end_time);
            path->origin.z = 0.0f;
            polar(path->unit_direction, static_cast<float>(path->start_angle), 1.0f);
            path->unit_direction.z = 0.0f;
            path->speed_change = command->float_r;
            path->angle_operand = command->float_s;
            if (command->int_a >= 0) {
                path->end_time = static_cast<float>(command->int_b) +
                    static_cast<float>(command->int_a);
                path = append_path_node(path->end_time);
                path->equation = 0;
                path->previous->evaluate(path->origin, path->initial_speed,
                                         path->start_angle.reference(), path->previous->end_time);
                path->origin.z = 0.0f;
                polar(path->unit_direction, static_cast<float>(path->start_angle), 1.0f);
                path->unit_direction.z = 0.0f;
                path->end_time = 999999.0f;
            } else {
                path->end_time = 999999.0f;
            }
            ++command_index;
            continue;
        }

        case 3: {
            CurveEquationInf* path = append_path_node(
                static_cast<float>(command->int_b));
            path->equation = 2;

            path->previous->evaluate(path->origin, path->initial_speed,
                                     path->start_angle.reference(), path->previous->end_time);
            path->origin.z = 0.0f;
            polar(path->unit_direction, static_cast<float>(path->start_angle), 1.0f);
            path->unit_direction.z = 0.0f;
            path->speed_change = command->float_r;
            path->angle_operand = command->float_s;
            if (command->int_a >= 0) {
                path->end_time = static_cast<float>(command->int_b) +
                    static_cast<float>(command->int_a);
                path = append_path_node(path->end_time);
                path->equation = 0;
                path->previous->evaluate(path->origin, path->initial_speed,
                                         path->start_angle.reference(), path->previous->end_time);
                path->origin.z = 0.0f;
                polar(path->unit_direction, static_cast<float>(path->start_angle), 1.0f);
                path->unit_direction.z = 0.0f;
                path->end_time = 999999.0f;
            } else {
                path->end_time = 999999.0f;
            }
            break;
        }

        case 4:
            active_command_words.low |= 0x10;
            commands.at(3).angle = command->float_r;
            commands.at(3).speed =
                command->float_s > (-999.0f) ? command->float_s : speed;
            commands.at(3).timer = 0;
            commands.at(3).duration_or_count = command->int_a_word;
            commands.at(3).limit_or_mode = command->int_b_word;
            commands.at(3).counter_or_edges = 0;
            commands.at(3).mode_or_edges = command->int_c_word;
            break;

        case 6:
            if (command->int_a > 0) {
                active_command_words.low |= 0x40;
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

        case 12:
            active_command_words.low |= 0x1000;
            commands.at(6).timer = command->int_a;
            break;

        case 30:
            if (command->int_a > 0) {
                active_command_words.low |= 0x40000000;
                commands.at(5).timer = command->int_a;
            } else {
                ++command_index;
                continue;
            }
            break;

        case 8:
            active_command_words.low |= 0x100;
            commands.at(11).timer = command->int_a;
            commands.at(11).duration_or_count = command->int_b_word;
            ++command_index;
            continue;

        case 9:
            context->bullet_controller()->file->bind_animation(
                &animation_0, type_to_script(command->int_a) + command->int_b);
            ++command_index;
            continue;

        case 10:
            state = 3;
            break;

        case 11:
            process_sound.request_effect_at(command->int_a, position.x);
            ++command_index;
            continue;

        case 13: {
            DebugAllocator<ShotMetadata> allocator;
            auto metadata = std::allocate_shared<ShotMetadata>(allocator);
            ShotMetadata* shot = metadata.get();
            ShotParameters spawn;

            polar(spawn.position, angle, length);
            spawn.position += position;
            spawn.position.z = 0.0f;
            shot->spread_pattern = static_cast<std::int16_t>(command->int_a);
            shot->initial_command_index = command->int_b_word;
            spawn.count = static_cast<std::int16_t>(command->int_c_word);
            spawn.rows = static_cast<std::int16_t>(command->int_d_word);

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
                        parameters.commands._Unchecked_begin(), 0x420);
            context->bullet_controller()->fire(spawn, std::move(metadata));
            ++command_index;
            if (erase_after != 0) {
                erase(0, 0);
                continue;
            }
        }
            continue;

        case 15:
            handle = command->int_a_word;
            ++command_index;
            continue;

        case 16:
            command_index = command->int_a_word;
            continue;

        case 7:
            cancel_protection_frames = command->int_a_word;
            break;

        case 31:
            trail_mode = 1;
            active_command_words.low |= 0x80000000;
            commands.at(7).speed = command->float_r;
            commands.at(7).angle = command->float_s;
            commands.at(7).velocity_or_target.x = command->float_m;
            commands.at(7).timer = 0;
            commands.at(7).duration_or_count = command->int_a_word;
            break;

        case 20:
            if (command->int_a_word != 0)
                set_animation_flag_byte_01_one(&animation_0);
            else
                set_animation_flag_byte_01_zero(&animation_0);
            ++command_index;
            continue;

        case 28:
            flag_fields.bit_4 = command->int_a_word;
            break;

        case 33:
            active_command_fields.graze_tint_suppressed = command->int_a_word;
            break;
        }

        ++command_index;
    }
}

} // namespace th20
