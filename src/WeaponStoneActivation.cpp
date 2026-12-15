#include "WeaponStoneInfo.hpp"
#include "ReplayRecords.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "GameController.hpp"
#include "ProgressRanges.hpp"
#include "NativeCardFinishViews.hpp"
namespace th20 {
void PlayerRecord::set_main_component_state(std::uint8_t value) { main_component_state=value; }
void PlayerRecord::set_focused_uses_main_stone(std::uint8_t value) { focused_uses_main_stone=value; }
void PlayerRecord::set_unfocused_uses_main_stone(std::uint8_t value) { unfocused_uses_main_stone=value; }
void PlayerRecord::set_passive_uses_main_stone(std::uint8_t value) { passive_uses_main_stone=value; }
void PlayerRecord::set_component_state(std::int32_t component, std::uint8_t value) {
    switch(component) {
    default:
    case 0: set_main_component_state(value); break;
    case 1: set_unfocused_uses_main_stone(value); break;
    case 2: set_focused_uses_main_stone(value); break;
    case 3: set_passive_uses_main_stone(value); break;
    }
}
std::uint8_t PlayerRecord::main_component_state_value() { return main_component_state; }
std::uint8_t PlayerRecord::focused_uses_main_stone_value() { return focused_uses_main_stone; }
std::uint8_t PlayerRecord::unfocused_uses_main_stone_value() { return unfocused_uses_main_stone; }

std::uint8_t PlayerRecord::component_state(std::int32_t component) {
    switch (component) {
    default:
    case 0: return main_component_state_value();
    case 1: return unfocused_uses_main_stone_value();
    case 2: return focused_uses_main_stone_value();
    case 3: return passive_uses_main_stone_value();
    }
}

void WeaponStoneInf::enable() {
    TaskInf::enable();
    configure_from_record(player_record(0)->character_value());
    if (current_game_controller->restart()) {
        for (auto component : ProgressComponents::all)
            player_record(0)->set_component_state(component,
                current_replay_record->saved_state_bytes()[0xec+component]);
    }
    weapon_stone_info(0)->reset_for_stage();
}
}
