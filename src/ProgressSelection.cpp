#include "EclProtocol.hpp"
#include "ProgressSaveManager.hpp"
#include "LockRegistry.hpp"
#include "Session.hpp"
#include "WindowState.hpp"

namespace th20 {

ScoreInf* progress_save_manager;

ProgressProfile* ScoreInf::profile(std::int32_t kind, std::int32_t index) {
    if (kind < 0 || kind >= 2 || index < 0 || index >= 9)
        return nullptr;
    return &current.profiles[kind][index];
}

ProgressProfile* ScoreInf::primary_profile() {
    return profile(session.primary_profile_kind(), session.primary_character_index());
}

ProgressProfile* ScoreInf::fallback_profile() { return &current.fallback; }

ProgressMetadata& ScoreInf::metadata() { return current.metadata; }

std::int32_t ScoreInf::verify_metadata() { return metadata().verify_integrity(); }

std::int32_t ScoreInf::configuration_choice(
    std::int32_t component, std::int32_t player) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    std::int32_t value;
    if (session.mode() == difficulty::extra)
        value = metadata().extra_choices[player][component];
    else
        value = metadata().choices[player][component];
    return value;
}

std::int32_t ProgressMetadata::verify_integrity() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    if (checksum != calculate_integrity())
        window_state.request_integrity_exit();
    return 0;
}

void WindowState::request_integrity_exit() { quit_requested = -2; }

} // namespace th20
