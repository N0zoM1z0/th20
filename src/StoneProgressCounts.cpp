#include "ProgressSaveManager.hpp"

#include "LockRegistry.hpp"

namespace th20 {

std::int32_t ProgressMetadata::stone_count(std::int32_t choice) {
    return stones[choice];
}

std::int32_t ProgressMetadata::used_stone_count(std::int32_t choice) {
    return used_stones.at(choice);
}

std::int32_t ProgressSaveManager::continue_statistic(std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().stone_count(choice);
}

std::int32_t ProgressSaveManager::used_stone_count(std::int32_t choice) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().used_stone_count(choice);
}

} // namespace th20
