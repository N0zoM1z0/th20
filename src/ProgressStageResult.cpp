#include "SystemProtocol.hpp"
#include "GameController.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "Graphics.hpp"
#include "LockRegistry.hpp"
#include "WindowState.hpp"

namespace th20 {
void Session::commit_elapsed_play_time() {
    if (!current_game_controller->replay_mode_value() && process_graphics.next_scene_value() != scene::none &&
        process_graphics.next_scene_value() != scene::quit) {
        const double elapsed = window_state.current_seconds() - play_time_start;
        if (elapsed >= 0.0) {
            progress_save_manager->metadata().add_play_time(static_cast<std::uint64_t>(elapsed * 100.0));
            progress_save_manager->primary_profile()->add_play_time(static_cast<std::uint64_t>(elapsed * 100.0));
        }
        play_time_start = window_state.current_seconds();
    }
}

void ProgressProfile::add_play_time(std::uint64_t hundredths) { statistics.play_time += hundredths; }

void ProgressMetadata::add_play_time(std::uint64_t hundredths) {
    play_time += hundredths;
    update_integrity();
}

void ProgressMetadata::increment_stone(std::uint32_t choice) {
    if (stones.at(choice) < 9u) ++stones.at(choice);
}

void ScoreInf::increment_continue_statistic(std::int32_t shot) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    metadata().increment_stone(shot);
    update_metadata();
}

std::int32_t ScoreInf::continue_flag(std::uint32_t flag) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().continue_flags.at(flag);
}

void ScoreInf::mark_continue_flag(std::int32_t flag) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    continue_flag_stack.at(continue_flag_count) = flag;
    ++continue_flag_count;
    metadata().continue_flags.at(flag) = 1;
    update_metadata();
}
} // namespace th20
