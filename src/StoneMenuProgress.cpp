#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "ProgressSaveManager.hpp"
#include "PlayerRecord.hpp"
#include "LockRegistry.hpp"
#include "Session.hpp"

namespace th20 {
void ScoreInf::update_metadata() { metadata().update_integrity(); }
std::int32_t ScoreInf::configuration_choice_forward(
        std::int32_t component, std::int32_t player) {
    return configuration_choice(component, player);
}
bool ScoreInf::configuration_available(std::int32_t player, std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return profile(player, choice)->statistics.no_continue_clear ? true : false;
}
void ScoreInf::set_configuration_choice(
        std::int32_t component, std::int32_t player, std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    if (component < 0 || component >= 4 || player < 0 || player >= 2 || choice < 0 || choice >= 9)
        return;
    if (session.mode() == difficulty::extra)
        metadata().extra_choices[player][component] = choice;
    else
        metadata().choices[player][component] = choice;
    update_metadata();
}
void ScoreInf::set_used_stones(std::uint32_t choice, std::uint32_t count) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().set_used_stones(choice, count);
    update_metadata();
}
void ScoreInf::register_used_stone(std::uint32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().register_used_stone(choice);
    update_metadata();
}
void ProgressMetadata::set_used_stones(std::uint32_t choice, std::uint32_t count) {
    used_stones.at(choice) = count;
}
void ProgressMetadata::register_used_stone(std::uint32_t choice) {
    if (used_stones.at(choice) < stones.at(choice)) ++used_stones.at(choice);
}
void PlayerRecord::set_starting_configuration(std::int32_t index, std::int32_t value) {
    switch (index) {
    case stone_role::main:
    default: set_main_stone(value); break;
    case stone_role::unfocused: set_unfocused_stone(value); break;
    case stone_role::focused: set_focused_stone(value); break;
    case stone_role::passive: set_passive_stone(value); break;
    }
}
} // namespace th20
