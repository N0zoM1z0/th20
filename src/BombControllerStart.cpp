#include "Bomb.hpp"
#include "DiagnosticAllocator.hpp"
#include "PlayerRecord.hpp"
#include "HudGauge.hpp"

namespace th20 {

// The native writable two-entry table dispatches the selected character.
// The factories themselves retain their separate reconstruction boundaries.
BombBaseInf* __cdecl create_reimu_bomb(std::int32_t index);
BombBaseInf* __cdecl create_marisa_bomb(std::int32_t index);
using BombFactory = BombBaseInf* (__cdecl*)(std::int32_t);
BombFactory bomb_factories[2] = {create_reimu_bomb, create_marisa_bomb};

std::int32_t BombInf::start_bomb() {
    process_allocator->release_object(active_bomb);
    active_bomb = nullptr;
    active_bomb = bomb_factories[context->player_record()->field_08_value()](view_index);
    active_bomb->start(view_index);
    active_state = 1;
    age = 0;
    context->player_record()->consume_bomb();
    PlayerRecord* record = player_record(0);
    record->add_field_5c(-200);
    return 0;
}

void PlayerRecord::consume_bomb() {
    --field_cc;
    if (field_cc < 0)
        field_cc = 0;
    if (field_cc > clamped_field_d8())
        field_cc = clamped_field_d8();
    if (current_front)
        current_front->update_progress_handles_6c(
            clamped_field_cc(), clamped_field_d0(), clamped_field_d8());
}

} // namespace th20
