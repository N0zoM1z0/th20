#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "Session.hpp"
#include "ClockScalar.hpp"
#include "Graphics.hpp"
#include "GraphicsPasses.hpp"
#include "ProgressSaveManager.hpp"
#include "TextLine.hpp"
#include "HudGauge.hpp"
#include "StageResource.hpp"
#include "ContextRelease.hpp"
#include "Bomb.hpp"
#include "Bullet.hpp"
#include "Item.hpp"
#include "EnemyController.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "FunctionChainController.hpp"
#include "EclDiagnostic.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern void* secondary_stage_background;
extern void* current_stage_clear;
void release_scene_task(void* task);
void destroy_stone_enemy_controller();
TaskInf* pause_task();

GameInf::~GameInf() {
    ecl_diagnostic_hint("shutdown GameTaskInf\n");
    clear_stage_clearing();
    if (progress_save_manager) progress_save_manager->commit();
    default_timer_clock.set(1.0f);
    graphics_scene_draw_hook = nullptr;
    graphics_overlay_draw_hook = nullptr;
    if (process_graphics.next_scene_value() == scene::retry_stage || process_graphics.next_scene_value() == scene::restart_replay) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        if (process_graphics.next_scene_value() == scene::reload_stage) session.set_unused_restart_flag(1);
        session.set_stage_restart(1);
    } else if (process_graphics.next_scene_value() == scene::title) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Goto Title\n");
    } else if (process_graphics.next_scene_value() == scene::title_score_entry) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Goto Title\n");
    } else if (process_graphics.next_scene_value() == scene::continue_game) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Continue\n");
        if (player_table().clamped_start_stage() != player_table().clamped_stage()) {
            session.increment_continue_count();
            session.set_continuing(1);
        }
        session.set_stage_restart(1);
    } else if (process_graphics.next_scene_value()) {
        // A pending scene takes no action here.
    }
    if (!session.advancing_stage_value()) {
        if (process_graphics.next_scene_value() != scene::ending && process_graphics.next_scene_value() != scene::title_score_entry)
            release_scene_task(current_replay_record);
        release_scene_task(process_stage_resource);
        release_scene_task(secondary_stage_background);
        release_scene_task(current_pause);
        release_scene_task(current_front);
        destroy_player(0);
        destroy_bullet_controller(0);
        destroy_item_controller(0);
        destroy_laser_controller(0);
        destroy_reward_popup_queue(0);
        destroy_stone_enemy_controller();
    } else {
        current_front->release_stage_resources();
        release_scene_task(secondary_stage_background);
        secondary_stage_background = process_stage_resource;
        TaskInf* pause = pause_task();
        pause->disable();
        TaskInf* bullets = bullet_controller(0);
        bullets->disable();
        static_cast<TaskInf*>(current_replay_record)->disable();
        item_controller(0)->initialize_pool();
    }
    if (!session.stage_restart_value() && !session.continuing_value()) {
        destroy_enemy_controller(0);
    } else {
        enemy_controller(0)->retire_for_transition();
    }
    particle_effect_info_for_session(0)->reset_requests();
    destroy_bomb_controller(0);
    destroy_card(0);
    weapon_stone_info(0)->retire_for_transition();
    TaskInf* weapon = weapon_stone_info(0);
    weapon->disable();
    TaskInf* menu = stone_menu_info();
    menu->disable();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_game_controller = nullptr;
    if (!(session.is_spell_practice() && session.stage_restart_value()) && !session.advancing_stage_value()
            && !((session.flags.bits >> session_flag::demo_playing_bit) & 1u)) {
        process_graphics.stop_background_music();
        process_sound.clear_queued_track();
    }
    process_sound.clear_effect_requests();
    if (session.stage_restart_value()) process_graphics.clear_color = 0;
    else process_graphics.clear_color = 0xff000000;
    release_scene_task(current_stage_clear);
}
} // namespace th20
