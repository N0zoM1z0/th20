#include "FrontStageLoading.hpp"
#include "HudGauge.hpp"
#include "StageDefinition.hpp"
#include "Session.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticLog.hpp"
#include "GameResourceIo.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

extern const char corrupt_data_message[];
std::uint8_t* prefetched_front_message;

std::int32_t FrontInf::load_stage_resources() {
    SprtGroupInf* loaded_file = current_animation_pool->find_or_load_file(6, current_stage_definition->logo_file);
    message_file = loaded_file;
    if (!loaded_file) {
        report_log_message(&diagnostic_log, corrupt_data_message);
        return -1;
    }
    if (prefetched_front_message != nullptr) {
        message_bytes = prefetched_front_message;
        ecl_diagnostic_hint("%s load Skip\n", current_stage_definition->message_files[
            session.primary_profile_kind() * 8 + session.primary_character_index()]);
        prefetched_front_message = nullptr;
    } else {
        message_bytes = read_game_resource(build_front_message_path(
            current_stage_definition->message_files[
                session.primary_profile_kind() * 8 + session.primary_character_index()]), nullptr, 0);
        if (!message_bytes) {
            report_log_message(&diagnostic_log, corrupt_data_message);
            return -1;
        }
    }
    stage_timer = 0;
    displayed_score = session.current_score();
    timer_seconds = -1;
    shown_timer_seconds = -1;
    return 0;
}

} // namespace th20
