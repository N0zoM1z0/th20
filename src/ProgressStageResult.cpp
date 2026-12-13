#include "GameController.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "Graphics.hpp"
#include "LockRegistry.hpp"
#include "NativeCardClockViews.hpp"
#include "WindowState.hpp"

namespace th20 {
void Session::commit_elapsed_play_time() {
    if (!current_game_controller->restart() && process_graphics.field_b0c_value() != -1 &&
        process_graphics.field_b0c_value() != 3) {
        const double elapsed = reinterpret_cast<NativeCardWindowTimeView&>(window_state).current_seconds_41cb10() - field_2b0;
        if (elapsed >= 0.0) {
            progress_save_manager_5c6108->metadata().add_play_time(static_cast<std::uint64_t>(elapsed * 100.0));
            progress_save_manager_5c6108->primary_profile()->add_play_time(static_cast<std::uint64_t>(elapsed * 100.0));
        }
        field_2b0 = reinterpret_cast<NativeCardWindowTimeView&>(window_state).current_seconds_41cb10();
    }
}

void ProgressProfile::add_play_time(std::uint64_t hundredths) { statistics.play_time += hundredths; }

void ProgressMetadata::add_play_time(std::uint64_t hundredths) {
    field_60 += hundredths;
    update_integrity();
}

void ProgressMetadata::increment_stone(std::uint32_t choice) {
    if (stones.at(choice) < 9u) ++stones.at(choice);
}

void ProgressSaveManager::increment_continue_statistic(std::int32_t shot) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().increment_stone(shot);
    update_metadata();
}

std::int32_t ProgressSaveManager::continue_flag(std::uint32_t flag) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().continue_flags.at(flag);
}

void ProgressSaveManager::mark_continue_flag(std::int32_t flag) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    field_124284.at(field_124280) = flag;
    ++field_124280;
    metadata().continue_flags.at(flag) = 1;
    update_metadata();
}
} // namespace th20
