// ProgressSaveManager queries used by the title menus. Each holds progress
// lock 20 for its whole body (strict /sdl GS and EH frames, as in the native).
#include "ProgressSaveManager.hpp"
#include "LockRegistry.hpp"
#include "ProgressRanges.hpp"
#include <mutex>

namespace th20 {

bool ProgressSaveManager::any_configuration_available(std::int32_t player) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return configuration_available(player, 0) || configuration_available(player, 1) ||
           configuration_available(player, 2) || configuration_available(player, 3) ||
           configuration_available(player, 4) || configuration_available(player, 5) ||
           configuration_available(player, 6) || configuration_available(player, 7);
}

std::uint32_t ProgressSaveManager::pop_metadata() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    field_124280--;
    const std::uint32_t value = field_124284.at(field_124280);
    update_metadata();
    return value;
}

std::uint32_t ProgressSaveManager::profile_statistic(
    std::int32_t index, std::int32_t kind, std::int32_t profile_index) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return profile(kind, profile_index)->statistics.second[index];
}

std::int32_t ProgressSaveManager::statistic_in_all_profiles(
    std::int32_t index, std::int32_t kind) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return profile_statistic(index, kind, 0) && profile_statistic(index, kind, 1) &&
           profile_statistic(index, kind, 2) && profile_statistic(index, kind, 3) &&
           profile_statistic(index, kind, 4) && profile_statistic(index, kind, 5) &&
           profile_statistic(index, kind, 6) && profile_statistic(index, kind, 7);
}

bool ProgressSaveManager::statistic_complete(std::int32_t index) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return statistic_in_all_profiles(index, 0) && statistic_in_all_profiles(index, 1);
}

bool ProgressSaveManager::any_player_configuration_available() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return any_configuration_available(0) || any_configuration_available(1);
}

void ProgressSaveManager::unlock_all() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    for (std::int32_t spell = 0; spell < 113; spell++)
        fallback_profile()->spells[spell].increment_attempt(0);
    for (auto character : ProgressCharacters::all) {
        for (auto index : ProgressProfiles::all) {
            profile(character, index)->statistics.field_40 = 1;
            for (std::int32_t mode = 0; mode < 6; mode++)
                for (std::int32_t entry = 0; entry < 8; entry++)
                    profile(character, index)->practice[mode][entry].field_09 = 1;
        }
    }
    update_metadata();
}

std::int32_t ProgressSaveManager::trophy_unlocked(std::int32_t id) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().trophies.at(id) ? 1 : 0;
}

} // namespace th20
