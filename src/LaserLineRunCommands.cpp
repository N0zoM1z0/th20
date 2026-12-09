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

// The native out-of-line move specialization is supplied by
// ShotSharedPtrMoveLegacy.cpp, as in the Bullet emitter.
namespace std {
template <>
__declspec(noinline)
shared_ptr<EtamaArgInf>&& move<shared_ptr<EtamaArgInf>&>(shared_ptr<EtamaArgInf>&) noexcept;
}

namespace th20 {

extern const float native_minus_999;
extern const float native_selector_min;
extern const float native_selector_player_lo;
extern const float native_zero_56e0e8;

void __fastcall set_animation_flag_byte_01_zero(Animation*);
void __fastcall set_animation_flag_byte_01_one(Animation*);

// Line's command interpreter occupies virtual slot +0x08. Its command
// cursor is independent of the 24 live ExtendedCommand state records.
void LaserLineInf::slot_08() {
    for (;;) {
        if (command_index >= parameters.commands.size())
            return;
        BulletCommand* command = &parameters.commands[command_index];
        const std::uint32_t opcode = command->opcode;
        if (opcode == 0)
            return;
        if (command->flags == 0 && active_commands != 0)
            return;

        switch (opcode) {
        case 0:
            active_command_words.low |= 1;
            commands.at(0).timer = 0;
            commands.at(0).vector_24.z = 0.0f;
            break;
        case 2:
            active_command_words.low |= 4;
            commands.at(1).scalar_10 = command->operand_00;
            commands.at(1).scalar_14 = select_bullet_aim(
                view_index, angle, position, command->operand_04, command->operand_08);
            commands.at(1).timer = 0;
            commands.at(1).word_30 = command->operand_10_word;
            polar(commands.at(1).vector_24, commands.at(1).scalar_14,
                  commands.at(1).scalar_10);
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case 21:
            active_command_words.low |= 0x200000;
            commands.at(10).scalar_10 = (command->operand_00 - field_7c) /
                static_cast<float>(command->operand_10);
            commands.at(10).scalar_14 = select_bullet_aim(
                view_index, angle, position, command->operand_04, command->operand_08);
            commands.at(10).timer = 0;
            commands.at(10).word_30 = command->operand_10_word;
            polar(commands.at(10).vector_24, commands.at(10).scalar_14,
                  commands.at(10).scalar_10);
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case 3:
            active_command_words.low |= 8;
            commands.at(2).scalar_10 = command->operand_00;
            commands.at(2).scalar_14 = command->operand_04;
            commands.at(2).timer = 0;
            commands.at(2).word_30 = command->operand_10_word;
            if (command_index != 0 && parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            break;
        case 4: {
            active_command_words.low |= 0x10;
            commands.at(3).scalar_14 = command->operand_00;
            commands.at(3).scalar_10 = command->operand_04 > native_minus_999
                ? command->operand_04 : field_7c;
            commands.at(3).timer = 0;
            commands.at(3).word_30 = command->operand_10_word;
            commands.at(3).word_34 = command->operand_14_word;
            commands.at(3).word_38 = 0;
            commands.at(3).word_3c = command->operand_18_word;
            break;
        }
        case 6: {
            if (command->operand_10 > 0) {
                active_command_words.low |= 0x40;
                if (command->operand_00 >= native_zero_56e0e8)
                    commands.at(4).scalar_10 = command->operand_00;
                else
                    commands.at(4).scalar_10 = field_7c;
                --command->operand_10;
                commands.at(4).word_34 = command->operand_10_word;
                commands.at(4).word_30 = 0;
                commands.at(4).word_38 = command->operand_14_word;
            }
            break;
        }
        case 12:
            active_command_words.low |= 0x1000;
            commands.at(6).timer = command->operand_10;
            break;
        case 30:
            if (command->operand_10 > 0) {
                active_command_words.low |= 0x40000000;
                commands.at(5).timer = command->operand_10;
            } else {
                ++command_index;
                continue;
            }
            break;
        case 8:
            timer_6bc = command->operand_10;
            ++command_index;
            continue;
        case 9:
            context->bullet_controller()->file->bind_animation(
                &animation_0, type_to_script(command->operand_10) + command->operand_14);
            ++command_index;
            continue;
        case 10:
            state = 3;
            break;
        case 11:
            process_sound.request_effect_at(command->operand_10, position.x);
            ++command_index;
            continue;
        case 13: {
            DebugAllocator<ShotMetadata> allocator;
            auto metadata = std::allocate_shared<ShotMetadata>(allocator);
            ShotMetadata* shot = metadata.get();
            ShotParameters spawn;
            polar(spawn.position, angle, field_74);
            spawn.position += position;
            spawn.position.z = 0.0f;
            shot->spread_pattern = static_cast<std::int16_t>(command->operand_10);
            shot->initial_command_index = command->operand_14_word;
            spawn.count = static_cast<std::int16_t>(command->operand_18);
            spawn.rows = static_cast<std::int16_t>(command->operand_1c);
            spawn.angle = native_selector_min >= command->operand_00
                ? angle
                : (command->operand_00 >= native_selector_player_lo
                    ? context->player()->direction_to(position) : command->operand_00);
            spawn.angle_step = command->operand_04;
            spawn.speed = native_selector_min >= command->operand_08
                ? field_7c : command->operand_08;
            spawn.speed_step = command->operand_0c;
            ++command;
            ++command_index;
            spawn.type = command->operand_10_word;
            spawn.color = command->operand_14_word;
            const std::uint32_t erase_after = command->operand_18_word;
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
        case 15:
            handle = command->operand_10_word;
            ++command_index;
            continue;
        case 16:
            if (command->operand_14 <= 0) {
                command_index = command->operand_10_word;
            } else if (field_6a8 == 0) {
                field_6a8 = command->operand_14_word;
                command_index = command->operand_10_word;
            } else if (field_6a8 == 1) {
                field_6a8 = 0;
                break;
            } else {
                --field_6a8;
                command_index = command->operand_10_word;
            }
            continue;
        case 7:
            field_6cc = command->operand_10_word;
            break;
        case 20:
            if (command->operand_10 != 0) {
                set_animation_flag_byte_01_one(&animation_0);
            } else {
                set_animation_flag_byte_01_zero(&animation_0);
            }
            ++command_index;
            continue;
        case 33:
            active_command_fields.bit_33 = command->operand_10_word;
            break;
        }
        ++command_index;
    }
}

} // namespace th20
