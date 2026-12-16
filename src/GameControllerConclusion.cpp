#include "EclProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TrophyInf.hpp"
#include "GameController.hpp"
#include "HudGauge.hpp"
#include "PauseInf.hpp"
#include "Session.hpp"
#include "ProgressSaveManager.hpp"
#include "Graphics.hpp"
#include "Player.hpp"
#include "ReplayRecords.hpp"

namespace th20 {
extern std::int32_t achievement_stage_mode;

void GameInf::request_stage_finish() {
    game_flags.bits |= game_flag::stage_finish_requested;
    finish_frames = 0;
}

void FrontInf::mark_stage_finished() { front_flags.fields.stage_finished = 1; }

void ProgressSpell::record_practice_score(std::uint64_t tens) {
    if (practice_high_score < tens * 10) practice_high_score = tens * 10;
}

std::int32_t GameInf::conclude_dialogue() {
    if (current_game_controller->replay_mode_value() &&
        (session.clamped_stage() == stage_number::extra || !current_replay_record->stage(session.clamped_stage() + 1))) {
        current_pause->open_replay_result();
        return 0;
    }
    { player(0)->suspend_option_animations(); }
    if (session.is_practice()) {
        if (current_game_controller->replay_mode_value()) {
            current_pause->open_replay_result();
        } else {
            if (session.is_spell_practice()) {
                progress_save_manager->primary_profile()->spells[session.clamped_practice_spell()]
                    .record_practice_score(session.current_score() / 10);
            }
            if (!current_game_controller->replay_mode_value() && !session.is_spell_practice()) {
                progress_save_manager->primary_profile()->practice[session.mode()][session.clamped_stage() - 1].cleared = 1;
            }
            current_pause->open_practice_result();
        }
    } else if (session.clamped_stage() == stage_number::last_main) {
        request_stage_finish();
        current_front->mark_stage_finished();
        session.commit_elapsed_play_time();
        if (!session.clamped_continue_count()) show_ending_trophy(session.mode() + 0x22);
        if (!player_table().clamped_miss_count()) {
            show_ending_trophy(0x26);
            if (session.mode() == difficulty::lunatic) show_ending_trophy(0x27);
        }
        if (progress_save_manager->continue_statistic(player_record(0)->main_stone_value()) < 9) {
            progress_save_manager->mark_continue_flag(player_record(0)->main_stone_value() + 1);
            progress_save_manager->increment_continue_statistic(player_record(0)->main_stone_value());
        }
        if (!current_game_controller->replay_mode_value()) {
            if (progress_save_manager->primary_profile()->statistics.first[session.mode()] < 99999) {
                ++progress_save_manager->primary_profile()->statistics.first[session.mode()];
            }
            if (!session.clamped_continue_count()) {
                if (progress_save_manager->primary_profile()->statistics.second[session.mode()] < 99999) {
                    ++progress_save_manager->primary_profile()->statistics.second[session.mode()];
                }
                if (session.mode() >= 1) {
                    progress_save_manager->primary_profile()->statistics.no_continue_clear = 1;
                    if (!progress_save_manager->continue_flag(
                        player_record(0)->character_value() * 8 + player_record(0)->main_stone_value() + 9)) {
                        progress_save_manager->mark_continue_flag(
                            player_record(0)->character_value() * 8 + player_record(0)->main_stone_value() + 9);
                    }
                }
            }
        }
    } else if (session.clamped_stage() == stage_number::extra) {
        current_front->mark_stage_finished();
        if (achievement_stage_mode >= 0) {
            process_graphics.request_scene(scene::title);
            achievement_stage_mode = achievement_challenge::none;
            return 0;
        }
        {
            show_ending_trophy(session.primary_profile_kind() * 8 + player_record(0)->main_stone_value() + 18);
            if (progress_save_manager->continue_statistic(player_record(0)->main_stone_value()) < 9) {
                progress_save_manager->mark_continue_flag(player_record(0)->main_stone_value() + 1);
                progress_save_manager->increment_continue_statistic(player_record(0)->main_stone_value());
            }
            // Clamp the miss count even for a replay, before deciding whether to record the clear.
            if (player_table().clamped_miss_count(), !current_game_controller->replay_mode_value()) {
                if (progress_save_manager->primary_profile()->statistics.first[session.mode()] < 99999) {
                    ++progress_save_manager->primary_profile()->statistics.first[session.mode()];
                }
                if (!session.clamped_continue_count()) {
                    if (progress_save_manager->primary_profile()->statistics.second[session.mode()] < 99999) {
                        ++progress_save_manager->primary_profile()->statistics.second[session.mode()];
                    }
                    progress_save_manager->primary_profile()->statistics.extra_no_continue_clear = 1;
                }
            }
            session.commit_elapsed_play_time();
            request_stage_finish();
        }
    } else {
        if (!current_game_controller->replay_mode_value() && !current_game_controller->replay_mode_value()) {
            progress_save_manager->primary_profile()->practice[session.mode()][session.clamped_stage() - 1].cleared = 1;
        }
        process_graphics.set_next_scene(scene::next_stage);
        player_table().advance_stage();
        session.set_advancing_stage(1);
    }
    return 0;
}
} // namespace th20
