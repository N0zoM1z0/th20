#include "LaserInfiniteInf.hpp"

namespace th20 {
void __fastcall set_animation_blend_normal(SprtInf*);
void __fastcall set_animation_blend_additive(SprtInf*);

void LaserInfiniteInf::run_commands() {
    for (;;) {
        if (command_index >= parameters.commands.size())
            return;
        if (static_cast<std::int32_t>(command_index) >= 24)
            return;
        BulletCommand* command = &parameters.commands[command_index];
        const std::uint32_t opcode = command->opcode;
        if (opcode == 0)
            return;
        if (command->flags == 0 && active_commands != 0)
            return;
        switch (opcode) {
        case 10:
            state = 3;
            break;
        case 7:
            cancel_protection_frames = command->int_a_word;
            break;
        case 20:
            if (command->int_a != 0)
                set_animation_blend_additive(&animation_0);
            else
                set_animation_blend_normal(&animation_0);
            ++command_index;
            continue;
        case 33:
            active_command_fields.graze_tint_suppressed = command->int_a_word;
            break;
        }
        ++command_index;
    }
}
} // namespace th20
