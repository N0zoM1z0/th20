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
#include "ParticleEffectInfoLookup26.hpp"
#include "FunctionChainController.hpp"
#include "EclDiagnostic.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern ProgressSaveManager* progress_save_manager_5c6108;
extern void* native_scene_task_5c60fc;
extern void* native_scene_task_5c06a0;
extern void* native_scene_task_5c60bc;
extern void* native_scene_task_5c6114;
void release_scene_task_4217c0(void* task);
void destroy_player_4feff0(std::int32_t index);
void destroy_reward_popup_queue_510830(std::int32_t index);
void destroy_stone_enemy_controller();
TaskInfo* pause_task_4bd590();

GameController::~GameController() {
    ecl_diagnostic_hint("shutdown GameTaskInf\n");
    clear_flag_6();
    if (progress_save_manager_5c6108) progress_save_manager_5c6108->commit();
    default_timer_clock.set(1.0f);
    graphics_scene_draw_hook = nullptr;
    graphics_overlay_draw_hook = nullptr;
    if (process_graphics.field_b0c_value() == 10 || process_graphics.field_b0c_value() == 11) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        if (process_graphics.field_b0c_value() == 22) session.set_flag1(1);
        session.set_flag0(1);
    } else if (process_graphics.field_b0c_value() == 4) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Goto Title\n");
    } else if (process_graphics.field_b0c_value() == 16) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Goto Title\n");
    } else if (process_graphics.field_b0c_value() == 14) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ecl_diagnostic_hint(" Continue\n");
        if (player_table().clamped_field_1f8() != player_table().clamped_field_1f4()) {
            session.increment_continue_count();
            session.set_flag4(1);
        }
        session.set_flag0(1);
    } else if (process_graphics.field_b0c_value()) {
        // Preserve the native fallback scene predicate.
    }
    if (!session.flag2_value()) {
        if (process_graphics.field_b0c_value() != 15 && process_graphics.field_b0c_value() != 16)
            release_scene_task_4217c0(native_scene_task_5c60fc);
        release_scene_task_4217c0(process_stage_resource);
        release_scene_task_4217c0(native_scene_task_5c06a0);
        release_scene_task_4217c0(native_scene_task_5c60bc);
        release_scene_task_4217c0(current_front);
        destroy_player_4feff0(0);
        destroy_bullet_controller(0);
        destroy_item_controller(0);
        destroy_laser_controller(0);
        destroy_reward_popup_queue_510830(0);
        destroy_stone_enemy_controller();
    } else {
        current_front->release_stage_resources();
        release_scene_task_4217c0(native_scene_task_5c06a0);
        native_scene_task_5c06a0 = process_stage_resource;
        TaskInfo* pause = pause_task_4bd590();
        pause->disable();
        TaskInfo* bullets = bullet_controller(0);
        bullets->disable();
        static_cast<TaskInfo*>(native_scene_task_5c60fc)->disable();
        item_controller(0)->initialize_pool();
    }
    if (!session.flag0_value() && !session.flag4_value()) {
        destroy_enemy_controller(0);
    } else {
        enemy_controller(0)->retire_for_transition();
    }
    particle_effect_info_for_session_437520(0)->reset_requests();
    destroy_bomb_controller(0);
    destroy_card(0);
    weapon_stone_info(0)->retire_for_transition();
    TaskInfo* weapon = weapon_stone_info(0);
    weapon->disable();
    TaskInfo* menu = stone_menu_info();
    menu->disable();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_game_controller = nullptr;
    if (!(session.field_70_is_two() && session.flag0_value()) && !session.flag2_value()
            && !((session.flags.bits >> 5) & 1u)) {
        process_graphics.stop_background_music();
        process_sound.clear_queued_track();
    }
    process_sound.clear_effect_requests();
    if (session.flag0_value()) process_graphics.clear_color = 0;
    else process_graphics.clear_color = 0xff000000;
    release_scene_task_4217c0(native_scene_task_5c6114);
}
} // namespace th20
