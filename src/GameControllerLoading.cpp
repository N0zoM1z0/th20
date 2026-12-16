#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "PauseInf.hpp"
#include "GameController.hpp"
#include "Session.hpp"
#include "ProgressSaveManager.hpp"
#include "StageDefinition.hpp"
#include "Graphics.hpp"
#include "GraphicsPasses.hpp"
#include "SprtCtrlInf.hpp"
#include "FPSInf.hpp"
#include "CardFinish.hpp"
#include "ScreenShakeChannels.hpp"
#include "ClockScalar.hpp"
#include "SoundInf.hpp"
#include "Player.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "EnemyController.hpp"
#include "FunctionChainController.hpp"
#include "FrontCreation.hpp"
#include "HudGauge.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "Item.hpp"
#include "Bullet.hpp"
#include "Bomb.hpp"
#include "CardCreation.hpp"
#include "LaserParameters.hpp"
#include <windows.h>

namespace th20 {

std::int32_t starting_new_game();

std::int32_t delay_before_loading() { return starting_new_game() == 0 ? 1 : 0; }

void GameInf::set_unread_game_flag(std::uint32_t value) {
    game_flags.fields.unread_flag = value;
}
Player* create_player(std::int32_t index);
class BackGroundInf;

BackGroundInf* create_stage_resource(const char* filename, std::int32_t index);
BulletInf* create_bullet_controller(std::int32_t index);
void create_task();
EnemyCtrlInf* create_enemy_controller(std::int32_t index, const char* filename);
std::int32_t __cdecl game_update_callback(void* owner);
std::int32_t __cdecl game_draw_callback(void* owner);
void __fastcall interrupt_sprite_label2(SprtInf* animation);

std::int32_t starting_credits[6] = {5, 5, 5, 5, 0, 0};
std::int32_t bounded_minimum_by_mode[6] = {10000, 10000, 10000, 10000, 10000, 100000};
std::int32_t bounded_maximum_by_mode[6] = {200000, 500000, 700000, 1000000, 500000, 1000000};
extern std::int32_t achievement_stage_mode;
extern char selected_replay_path[256];

std::int32_t GameInf::load() {
    const char* background_filename;

    current_fps->reset_time_slot(0);
    load_stage = 0;
    clear_stage_clearing();
    ++load_stage;
    game_flags.bits |= game_flag::loading;
    // Read the signed field at +0x18 of the first 0x28-byte renderer slot.
    // Only the observed byte stride and field are modeled here.
    while (*reinterpret_cast<const std::int32_t*>(
        reinterpret_cast<const std::uint8_t(*)[0x28]>(current_animation_pool)[0] + 0x18) >= 0) {
        if (process_graphics.flags.shutdown_request != 0) goto failed;
        Sleep(1);
    }
    if (delay_before_loading()) Sleep(60);
    process_graphics.scene_surface_sprite->interrupt(2);
    process_graphics.scene_surface_sprite->update();
    default_timer_clock.set(1.0f);
    current_game_controller->game_flags.bits &= ~game_flag::stage_finish_requested;
    current_game_controller->game_flags.bits &= ~game_flag::stage_clearing;
    set_unread_game_flag(0);
    player_table().set_stage_frames(0);
    player_table().set_music_frames(0);

    player_record(0)->set_main_stone_choice(progress_save_manager->configuration_choice(
        0, player_record(0)->character_value()));
    player_record(0)->set_unfocused_stone_choice(progress_save_manager->configuration_choice(
        1, player_record(0)->character_value()));
    player_record(0)->set_focused_stone_choice(progress_save_manager->configuration_choice(
        2, player_record(0)->character_value()));
    player_record(0)->set_passive_stone_choice(progress_save_manager->configuration_choice(
        3, player_record(0)->character_value()));
    player_record(0)->set_main_stone(progress_save_manager->configuration_choice(
        0, player_record(0)->character_value()));
    player_record(0)->set_unfocused_stone(progress_save_manager->configuration_choice(
        1, player_record(0)->character_value()));
    player_record(0)->set_focused_stone(progress_save_manager->configuration_choice(
        2, player_record(0)->character_value()));
    player_record(0)->set_passive_stone(progress_save_manager->configuration_choice(
        3, player_record(0)->character_value()));
    weapon_stone_info(0)->configure_from_record(player_record(0)->character_value());
    session.context(0).set_player_record(&player_table().player(0));

    if (starting_new_game()) {
        session.credits = starting_credits[session.mode()];
        session.set_start_stage(current_stage_definition->stage);
        player_table().reset_for_load();
        if (session.clamped_stage() == stage_number::extra && session.mode() < 4)
            session.set_mode(difficulty::extra);
        if (session.is_spell_practice()) {
            session.set_high_score(progress_save_manager->profile(session.primary_profile_kind(),
                progress_save_manager->configuration_choice(0, session.primary_profile_kind()))
                ->spells[session.clamped_practice_spell()].practice_high_score);
            session.set_high_score_continues(0);
        } else if (session.is_practice()) {
            session.set_high_score(progress_save_manager->profile(session.primary_profile_kind(),
                progress_save_manager->configuration_choice(0, session.primary_profile_kind()))
                ->practice[session.mode()][session.clamped_stage() - 1].score);
            session.set_high_score_continues(0);
        } else {
            session.set_high_score(progress_save_manager->profile(session.primary_profile_kind(),
                progress_save_manager->configuration_choice(0, session.primary_profile_kind()))
                ->scores[session.mode()][0].score);
            session.set_high_score_continues(static_cast<std::int8_t>(progress_save_manager
                ->primary_profile()->scores[session.mode()][0].continues));
        }
        if (!session.continuing_value()) session.set_continue_count(0);
        {
            player_record(0)->set_graze_count(0);
            session.set_primary_score(0);
            session.table.reset_for_load();
            player_record(0)->set_weapon_gauge(0);
        }
        session.table.set_bounded_minimum(bounded_minimum_by_mode[session.mode()] * 100);
        session.table.set_bounded_maximum(bounded_maximum_by_mode[session.mode()] * 100);
        session.table.set_scaled_bounded_value(static_cast<float>(session.table.bounded_minimum_value()) / 100.0f);
        if (session.is_spell_practice()) {
            player_record(0)->set_max_lives(7);
            player_record(0)->set_max_bombs(7);
            player_record(0)->set_lives(0);
            player_record(0)->set_bombs(0);
        } else if (!session.is_practice()) {
            player_record(0)->set_max_lives(7);
            player_record(0)->set_max_bombs(7);
            player_record(0)->set_lives(2);
            player_record(0)->set_bombs(2);
        } else {
            if (session.practice_lives == 0) {
                player_record(0)->set_max_lives(7);
                player_record(0)->set_max_bombs(7);
                player_record(0)->set_lives(7);
            } else {
                player_record(0)->set_lives(session.practice_lives - 1);
                player_record(0)->set_max_lives(7);
            }
        }
        if (!create_player(0)) goto failed;
        if (session.is_spell_practice())
            player_record(0)->set_power(player_record(0)->starting_power() * 4);
        else if (session.clamped_stage() <= 1)
            player_record(0)->set_power(player_record(0)->starting_power());
        else if (session.clamped_stage() == stage_number::extra)
            player_record(0)->set_power(player_record(0)->starting_power());
        else
            player_record(0)->set_power(player_record(0)->starting_power() * 4);
        session.clear_high_score_beaten();
        if (!replay_mode_value() && achievement_stage_mode < 0 &&
            static_cast<std::int32_t>(progress_save_manager->primary_profile()->play_count) < 9999999)
            ++progress_save_manager->primary_profile()->play_count;
    } else {
        if (session.current_score() > session.high_score_value())
            session.set_high_score(session.current_score());
    }

    update_node = register_update_disabled(update_priority::game_controller, game_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::game_controller, game_draw_callback, this);
    configuration = process_graphics.configuration;
    session.set_stage(current_stage_definition->stage);
    background_filename = current_stage_definition->background_file;
    if (current_stage_definition->stage == 4) {
        switch (player_record(0)->main_stone_value()) {
        case stone_choice::red:
        case stone_choice::red_2: background_filename = "st04b.std"; break;
        case stone_choice::blue:
        case stone_choice::blue_2: background_filename = "st04d.std"; break;
        case stone_choice::yellow:
        case stone_choice::yellow_2: background_filename = "st04c.std"; break;
        case stone_choice::green:
        case stone_choice::green_2: background_filename = "st04a.std"; break;
        }
    }
    if (!session.advancing_stage_value()) {
        if (!create_replay(replay_mode, selected_replay_path)) goto failed;
        if (!create_stage_resource(background_filename, 0)) goto failed;
        if (!create_front_controller()) goto failed;
        if (!create_bullet_controller(0)) goto failed;
        if (!create_item_controller(0)) goto failed;
        if (!create_laser_controller(0)) goto failed;
        if (!create_pause()) goto failed;
        if (!create_item_reward_popup_queue(0)) goto failed;
        create_task();
    } else {
        current_replay_record->begin_stage();
        current_front->load_stage_resources();
        if (!create_stage_resource(background_filename, 0)) goto failed;
    }
    if (!session.stage_restart_value() && !session.continuing_value()) {
        if (!create_enemy_controller(0, current_stage_definition->ecl_file)) goto failed;
    } else {
        enemy_controller(0)->reset_for_stage(current_stage_definition->ecl_file);
    }
    if (!create_bomb_controller(0)) goto failed;
    if (!create_card(0)) goto failed;
    progress_save_manager->commit();
    if (!(session.flags.bits >> session_flag::demo_playing_bit & 1u)) {
        if (!session.is_spell_practice()) process_graphics.stop_background_music();
        process_graphics.preload_stage_music(0, current_stage_definition->music_paths[0]);
        process_graphics.preload_stage_music(1, current_stage_definition->music_paths[1]);
    }
    current_fps->set_expected_frame_total(0.0);
    current_fps->set_presented_frame_total(0.0);
    frame_timer = 0;
    while (process_sound.commands[0].type)
        Sleep(16);
    particle_effect_info_for_session(0)->wait_until_ready();
    player(0)->rebuild_option_animations(-1);
    unread_load_value = 60;
    process_graphics.finish_load();
    game_flags.bits &= ~game_flag::loading;
    session.set_stage_restart(0);
    session.set_advancing_stage(0);
    session.set_continuing(0);
    process_graphics.sub_thread.close_and_detach();
    screen_effect_cancel_frames = 0;
    graphics_scene_draw_hook = nullptr;
    graphics_overlay_draw_hook = nullptr;
    interrupt_sprite_label2(process_graphics.scene_surface_sprite);
    interrupt_sprite_label2(process_graphics.overlay_surface_sprite);
    interrupt_sprite_label2(process_graphics.front_surface_sprite);
    interrupt_sprite_label2(process_graphics.game_frame_sprite);
    if (!current_game_controller->replay_mode_value() && !session.is_practice())
        progress_save_manager->primary_profile()
            ->practice[session.mode()][session.clamped_stage() - 1].reached = 1;
    session.capture_load_time();
    static_cast<TaskInf*>(this)->enable();
    return 0;

failed:
    game_flags.bits |= game_flag::load_failed;
    process_graphics.fail_load();
    process_graphics.sub_thread.close_and_detach();
    static_cast<TaskInf*>(this)->enable();
    return -1;
}

} // namespace th20
