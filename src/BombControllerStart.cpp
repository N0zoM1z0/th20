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
    active_bomb = bomb_factories[context->player_record()->character_value()](view_index);
    active_bomb->start(view_index);
    active_state = 1;
    age = 0;
    context->player_record()->consume_bomb();
    PlayerRecord* record = player_record(0);
    record->add_stone_gauge(-200);
    return 0;
}

void PlayerRecord::consume_bomb() {
    --bombs;
    if (bombs < 0)
        bombs = 0;
    if (bombs > clamped_max_bombs())
        bombs = clamped_max_bombs();
    if (current_front)
        current_front->update_bomb_icons(
            clamped_bombs(), clamped_bomb_pieces(), clamped_max_bombs());
}

} // namespace th20
