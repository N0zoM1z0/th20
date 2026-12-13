#include "GameController.hpp"
#include "HudGauge.hpp"
#include "PauseInf.hpp"
#include "Session.hpp"
#include "ProgressSaveManager.hpp"
#include "Graphics.hpp"
#include "Player.hpp"
#include "ReplayRecords.hpp"

namespace th20 {
extern void* native_scene_task_5c60bc;
extern std::int32_t native_starting_mode_5afcfc;
struct TrophyInf;
TrophyInf* __cdecl show_ending_trophy(std::int32_t index);

void GameController::request_stage_finish() {
    game_flags.bits |= 0x80;
    field_10c = 0;
}

void FrontInf::mark_stage_finished() { front_flags.fields.bit_4 = 1; }

void ProgressSpell::record_practice_score(std::uint64_t tens) {
    if (field_d8 < tens * 10) field_d8 = tens * 10;
}

std::int32_t GameController::conclude_dialogue() {
    if (current_game_controller->restart() &&
        (session.clamped_field_1f4() == 7 || !current_replay_record->stage(session.clamped_field_1f4() + 1))) {
        static_cast<PauseInf*>(native_scene_task_5c60bc)->open_replay_result();
        return 0;
    }
    { player(0)->suspend_option_animations(); }
    if (session.field_70_nonzero()) {
        if (current_game_controller->restart()) {
            static_cast<PauseInf*>(native_scene_task_5c60bc)->open_replay_result();
        } else {
            if (session.field_70_is_two()) {
                progress_save_manager_5c6108->primary_profile()->spells[session.clamped_field_204()]
                    .record_practice_score(session.current_score() / 10);
            }
            if (!current_game_controller->restart() && !session.field_70_is_two()) {
                progress_save_manager_5c6108->primary_profile()->practice[session.mode()][session.clamped_field_1f4() - 1].field_08 = 1;
            }
            static_cast<PauseInf*>(native_scene_task_5c60bc)->open_practice_result();
        }
    } else if (session.clamped_field_1f4() == 6) {
        request_stage_finish();
        current_front->mark_stage_finished();
        session.commit_elapsed_play_time();
        if (!session.clamped_continue_count()) show_ending_trophy(session.mode() + 0x22);
        if (!player_table().clamped_field_208()) {
            show_ending_trophy(0x26);
            if (session.mode() == 3) show_ending_trophy(0x27);
        }
        if (progress_save_manager_5c6108->continue_statistic(player_record(0)->field_0c_value()) < 9) {
            progress_save_manager_5c6108->mark_continue_flag(player_record(0)->field_0c_value() + 1);
            progress_save_manager_5c6108->increment_continue_statistic(player_record(0)->field_0c_value());
        }
        if (!current_game_controller->restart()) {
            if (progress_save_manager_5c6108->primary_profile()->statistics.first[session.mode()] < 99999) {
                ++progress_save_manager_5c6108->primary_profile()->statistics.first[session.mode()];
            }
            if (!session.clamped_continue_count()) {
                if (progress_save_manager_5c6108->primary_profile()->statistics.second[session.mode()] < 99999) {
                    ++progress_save_manager_5c6108->primary_profile()->statistics.second[session.mode()];
                }
                if (session.mode() >= 1) {
                    progress_save_manager_5c6108->primary_profile()->statistics.field_40 = 1;
                    if (!progress_save_manager_5c6108->continue_flag(
                        player_record(0)->field_08_value() * 8 + player_record(0)->field_0c_value() + 9)) {
                        progress_save_manager_5c6108->mark_continue_flag(
                            player_record(0)->field_08_value() * 8 + player_record(0)->field_0c_value() + 9);
                    }
                }
            }
        }
    } else if (session.clamped_field_1f4() == 7) {
        current_front->mark_stage_finished();
        if (native_starting_mode_5afcfc >= 0) {
            process_graphics.request_scene(4);
            native_starting_mode_5afcfc = -1;
            return 0;
        }
        {
            show_ending_trophy(session.primary_profile_kind() * 8 + player_record(0)->field_0c_value() + 18);
            if (progress_save_manager_5c6108->continue_statistic(player_record(0)->field_0c_value()) < 9) {
                progress_save_manager_5c6108->mark_continue_flag(player_record(0)->field_0c_value() + 1);
                progress_save_manager_5c6108->increment_continue_statistic(player_record(0)->field_0c_value());
            }
            // Clamp the miss count even for a replay, before deciding whether to record the clear.
            if (player_table().clamped_field_208(), !current_game_controller->restart()) {
                if (progress_save_manager_5c6108->primary_profile()->statistics.first[session.mode()] < 99999) {
                    ++progress_save_manager_5c6108->primary_profile()->statistics.first[session.mode()];
                }
                if (!session.clamped_continue_count()) {
                    if (progress_save_manager_5c6108->primary_profile()->statistics.second[session.mode()] < 99999) {
                        ++progress_save_manager_5c6108->primary_profile()->statistics.second[session.mode()];
                    }
                    progress_save_manager_5c6108->primary_profile()->statistics.field_44 = 1;
                }
            }
            session.commit_elapsed_play_time();
            request_stage_finish();
        }
    } else {
        if (!current_game_controller->restart() && !current_game_controller->restart()) {
            progress_save_manager_5c6108->primary_profile()->practice[session.mode()][session.clamped_field_1f4() - 1].field_08 = 1;
        }
        process_graphics.set_next_scene_4be250(12);
        player_table().advance_stage();
        session.set_flag2(1);
    }
    return 0;
}
} // namespace th20
