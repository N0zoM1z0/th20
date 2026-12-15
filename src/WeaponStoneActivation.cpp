#include "WeaponStoneInfo.hpp"
#include "ReplayRecords.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "GameController.hpp"
#include "ProgressRanges.hpp"
#include "NativeCardFinishViews.hpp"
namespace th20 {
void PlayerRecord::set_field_2c(std::uint8_t value) { field_2c=value; }
void PlayerRecord::set_field_2d(std::uint8_t value) { field_2d=value; }
void PlayerRecord::set_field_2e(std::uint8_t value) { field_2e=value; }
void PlayerRecord::set_field_2f(std::uint8_t value) { field_2f=value; }
void PlayerRecord::set_component_state(std::int32_t component, std::uint8_t value) {
    switch(component) {
    default:
    case 0: set_field_2c(value); break;
    case 1: set_field_2e(value); break;
    case 2: set_field_2d(value); break;
    case 3: set_field_2f(value); break;
    }
}
std::uint8_t PlayerRecord::field_2c_value() { return field_2c; }
std::uint8_t PlayerRecord::field_2d_value() { return field_2d; }
std::uint8_t PlayerRecord::field_2e_value() { return field_2e; }

std::uint8_t PlayerRecord::component_state(std::int32_t component) {
    switch (component) {
    default:
    case 0: return field_2c_value();
    case 1: return field_2e_value();
    case 2: return field_2d_value();
    case 3: return field_2f_value();
    }
}

void WeaponStoneInf::enable() {
    TaskInf::enable();
    configure_from_record(player_record(0)->field_08_value());
    if (current_game_controller->restart()) {
        for (auto component : ProgressComponents::all)
            player_record(0)->set_component_state(component,
                current_replay_record->saved_state_bytes()[0xec+component]);
    }
    weapon_stone_info(0)->reset_for_stage();
}
}
