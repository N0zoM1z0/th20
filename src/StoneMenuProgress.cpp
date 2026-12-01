#include "ProgressSaveManager.hpp"
#include "PlayerRecord.hpp"
#include "LockRegistry.hpp"
#include "Session.hpp"

namespace th20 {
void ProgressSaveManager::update_metadata() { metadata().update_integrity(); }
std::int32_t ProgressSaveManager::configuration_choice_forward(
        std::int32_t component, std::int32_t player) {
    return configuration_choice(component, player);
}
bool ProgressSaveManager::configuration_available(std::int32_t player, std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return profile(player, choice)->statistics.field_40 ? true : false;
}
void ProgressSaveManager::set_configuration_choice(
        std::int32_t component, std::int32_t player, std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    if (component < 0 || component >= 4 || player < 0 || player >= 2 || choice < 0 || choice >= 9)
        return;
    if (session.mode() == 4)
        metadata().extra_choices[player][component] = choice;
    else
        metadata().choices[player][component] = choice;
    update_metadata();
}
void ProgressSaveManager::set_used_stones(std::uint32_t choice, std::uint32_t count) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().set_used_stones(choice, count);
    update_metadata();
}
void ProgressSaveManager::register_used_stone(std::uint32_t choice) {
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
    case 0:
    default: set_field_0c(value); break;
    case 1: set_field_14(value); break;
    case 2: set_field_10(value); break;
    case 3: set_field_18(value); break;
    }
}
} // namespace th20
