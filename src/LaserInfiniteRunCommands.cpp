#include "GameplayProtocol.hpp"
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
        if (opcode == bullet_command::end)
            return;
        if (command->flags == 0 && active_commands != 0)
            return;
        switch (opcode) {
        case bullet_command::cancel_self:
            state = 3;
            break;
        case bullet_command::set_collision_cooldown:
            cancel_protection_frames = command->int_a_word;
            break;
        case bullet_command::set_blend_mode:
            if (command->int_a != 0)
                set_animation_blend_additive(&body_animation);
            else
                set_animation_blend_normal(&body_animation);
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
