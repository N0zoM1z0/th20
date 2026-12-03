// ProgressSaveManager queries used by the title menus. Each holds progress
// lock 20 for its whole body (strict /sdl GS and EH frames, as in the native).
#include "ProgressSaveManager.hpp"
#include "LockRegistry.hpp"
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

} // namespace th20
