#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "BulletStyle.hpp"
#include "Context.hpp"
#include "DebugAllocator.hpp"
#include "LaserCurveInf.hpp"
#include "MotionMath.hpp"
#include "Player.hpp"
#include "ShotMetadata.hpp"
#include "SoundInf.hpp"
#include <cstdint>
#include <cstring>
#include <memory>
#include <utility>

namespace th20 {

extern const float native_minus_999;
extern const float native_selector_min;
extern const float native_selector_player_lo;
extern const float native_zero_56e0e8;
extern const float native_one_56c8cc;
extern const float native_curve_path_end_time;

void __fastcall set_animation_flag_byte_01_zero(Animation*);
void __fastcall set_animation_flag_byte_01_one(Animation*);

void LaserCurveInf::slot_08() {
    for (;;) {
        if (command_index >= parameters.commands.size() || command_index > 0x17)
            return;

        BulletCommand* command = &parameters.commands[command_index];
        const std::uint32_t opcode = command->opcode;
        if (opcode == 0)
            return;

        if (command->flags == 0 &&
            (active_command_words.low != 0 || active_command_words.high != 0))
            return;

        const std::uint64_t opcode_bit = std::uint64_t{1} << opcode;
        if ((active_commands & opcode_bit) != 0)
            return;

        switch (opcode) {
        case 0:
            active_command_words.low |= 1;
            commands.at(0).timer = 0;
            commands.at(0).vector_24.z = 0.0f;
            break;

        case 2: {
            LaserCurvePathState* path = append_path_node(
                static_cast<float>(static_cast<std::int32_t>(command->operand_14_real)));
            path->field_10 = 1;

            LaserCurvePathState* previous = path->previous;
            previous->evaluate(path->vector_20, path->field_30,
                               path->angle_2c, previous->field_0c);
            path->vector_20.z = 0.0f;

            polar(path->vector_14, static_cast<float>(path->angle_2c),
                  native_one_56c8cc);
            path->vector_14.z = 0.0f;
            path->field_34 = command->operand_00;
            path->field_38 = command->operand_04;

            const std::int32_t duration =
                static_cast<std::int32_t>(command->operand_10_real);
            if (duration < 0) {
                path->field_0c = native_curve_path_end_time;
            } else {
                path->field_0c =
                    static_cast<float>(static_cast<std::int32_t>(command->operand_14_real)) +
                    static_cast<float>(duration);

                LaserCurvePathState* end = append_path_node(path->field_0c);
                end->field_10 = 0;
                previous = end->previous;
                previous->evaluate(end->vector_20, end->field_30,
                                   end->angle_2c, previous->field_0c);
                end->vector_20.z = 0.0f;

                polar(end->vector_14, static_cast<float>(end->angle_2c),
                      native_one_56c8cc);
                end->vector_14.z = 0.0f;
                end->field_0c = native_curve_path_end_time;
            }
            break;
        }

        case 3: {
            LaserCurvePathState* path = append_path_node(
                static_cast<float>(static_cast<std::int32_t>(command->operand_14_real)));
            path->field_10 = 2;

            LaserCurvePathState* previous = path->previous;
            previous->evaluate(path->vector_20, path->field_30,
                               path->angle_2c, previous->field_0c);
            path->vector_20.z = 0.0f;

            polar(path->vector_14, static_cast<float>(path->angle_2c),
                  native_one_56c8cc);
            path->vector_14.z = 0.0f;
            path->field_34 = command->operand_00;
            path->field_38 = command->operand_04;

            const std::int32_t duration =
                static_cast<std::int32_t>(command->operand_10_real);
            if (duration < 0) {
                path->field_0c = native_curve_path_end_time;
            } else {
                path->field_0c =
                    static_cast<float>(static_cast<std::int32_t>(command->operand_14_real)) +
                    static_cast<float>(duration);

                LaserCurvePathState* end = append_path_node(path->field_0c);
                end->field_10 = 0;
                previous = end->previous;
                previous->evaluate(end->vector_20, end->field_30,
                                   end->angle_2c, previous->field_0c);
                end->vector_20.z = 0.0f;

                polar(end->vector_14, static_cast<float>(end->angle_2c),
                      native_one_56c8cc);
                end->vector_14.z = 0.0f;
                end->field_0c = native_curve_path_end_time;
            }
            break;
        }

        case 4:
            active_command_words.low |= 0x10;
            commands.at(3).scalar_14 = command->operand_00;
            commands.at(3).scalar_10 =
                command->operand_04 <= native_minus_999 ? field_7c : command->operand_04;
            commands.at(3).timer = 0;
            commands.at(3).word_30 = command->operand_10_word;
            commands.at(3).word_34 = command->operand_14_word;
            commands.at(3).word_38 = 0;
            commands.at(3).word_3c = command->operand_18_word;
            break;

        case 6:
            if (static_cast<std::int32_t>(command->operand_10_real) > 0) {
                active_command_words.low |= 0x40;
                if (command->operand_00 < native_zero_56e0e8)
                    commands.at(4).scalar_10 = field_7c;
                else
                    commands.at(4).scalar_10 = command->operand_00;

                command->operand_10_real =
                    static_cast<float>(static_cast<std::int32_t>(command->operand_10_real) - 1);
                commands.at(4).word_34 = command->operand_10_word;
                commands.at(4).word_30 = 0;
                commands.at(4).word_38 = command->operand_14_word;
                break;
            }
            ++command_index;
            continue;

        case 12:
            active_command_words.low |= 0x1000;
            commands.at(6).timer =
                static_cast<std::int32_t>(command->operand_10_real);
            break;

        case 30:
            if (static_cast<std::int32_t>(command->operand_10_real) > 0) {
                active_command_words.high |= 0x40000000;
                commands.at(5).timer =
                    static_cast<std::int32_t>(command->operand_10_real);
                break;
            }
            ++command_index;
            continue;

        case 8:
            active_command_words.low |= 0x100;
            commands.at(11).timer =
                static_cast<std::int32_t>(command->operand_10_real);
            commands.at(11).word_30 = command->operand_14_word;
            ++command_index;
            continue;

        case 9: {
            AnimationFile* file = context->laser_controller()->file;
            const std::int32_t script =
                type_to_script(static_cast<std::int32_t>(command->operand_10_real)) +
                static_cast<std::int32_t>(command->operand_14_real);
            file->bind_animation(&animation_0, script);
            ++command_index;
            continue;
        }

        case 10:
            state = 3;
            break;

        case 11:
            process_sound.request_effect_at(
                static_cast<std::int32_t>(command->operand_10_real), position.x);
            ++command_index;
            continue;

        case 13: {
            auto shot =
                std::allocate_shared<ShotMetadata>(DebugAllocator<ShotMetadata>{});
            ShotParameters spawn;

            shot->field_38 = static_cast<std::int16_t>(command->operand_10_word);
            shot->field_44 = command->operand_14_word;

            polar(spawn.position, angle, field_74);
            spawn.position += position;
            spawn.position.z = 0.0f;
            spawn.count = static_cast<std::int16_t>(command->operand_18_word);
            spawn.rows = static_cast<std::int16_t>(command->operand_1c_word);

            const float current_angle = static_cast<float>(angle);
            if (command->operand_00 > native_selector_min) {
                if (command->operand_00 < native_selector_player_lo)
                    spawn.angle = command->operand_00;
                else
                    spawn.angle = context->player()->direction_to(position);
            } else {
                spawn.angle = current_angle;
            }
            spawn.angle_step = command->operand_04;
            spawn.speed = command->operand_08 > native_selector_min
                ? command->operand_08 : field_7c;
            spawn.speed_step = command->operand_0c;

            ++command;
            ++command_index;
            spawn.type = command->operand_10_word;
            spawn.color = command->operand_14_word;
            const std::uint32_t erase_after = command->operand_18_word;

            std::memcpy(shot->commands._Unchecked_begin(),
                        parameters.commands._Unchecked_begin(), 0x420);
            context->bullet_controller()->fire(spawn, std::move(shot));
            ++command_index;
            if (erase_after == 0.0f) {
            } else {
                erase(0, 0);
                continue;
            }
            continue;
        }

        case 15:
            handle = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(command->operand_10_real));
            ++command_index;
            continue;

        case 16:
            command_index = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(command->operand_10_real));
            continue;

        case 7:
            field_6cc = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(command->operand_10_real));
            break;

        case 31:
            field_1324 = 1;
            active_command_words.high |= 0x80000000;
            commands.at(7).scalar_10 = command->operand_00;
            commands.at(7).scalar_14 = command->operand_04;
            commands.at(7).vector_24.x = command->operand_08;
            commands.at(7).timer = 0;
            commands.at(7).word_30 = command->operand_10_word;
            break;

        case 20:
            if (command->operand_10_word == 0)
                set_animation_flag_byte_01_zero(&animation_0);
            else
                set_animation_flag_byte_01_one(&animation_0);
            ++command_index;
            continue;

        case 28:
            state = (state & 0xffffffefu) |
                ((static_cast<std::uint32_t>(command->operand_10_real) & 1u) << 4);
            break;

        case 33:
            active_command_fields.bit_33 =
                static_cast<std::uint32_t>(command->operand_10_real);
            break;
        }

        ++command_index;
    }
}

} // namespace th20
