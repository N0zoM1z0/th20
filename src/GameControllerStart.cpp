#include "PauseInf.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "StageResource.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "Player.hpp"
#include "Item.hpp"
#include "EnemyController.hpp"
#include "EnemySpawn.hpp"
#include "LaserParameters.hpp"
#include "HudGauge.hpp"
#include "HitCtrlInf.hpp"
#include "Bomb.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "Card.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemResourceOwners.hpp"
#include "TextLine.hpp"
#include "StageDefinition.hpp"
#include "NativeCardFinishViews.hpp"
#include "NativeScreenEffect.hpp"

namespace th20 {

extern void* native_scene_task_5c60fc;
extern void* native_scene_task_5c06a0;
TaskInfo* front_task();
TaskInfo* pause_task_4bd590();

std::int32_t GameController::initialize_first_frame() {
    game_flags.bits |= 0x4000000u;
    if (game_flags.bits >> 3 & 1u) {
        process_graphics.bail_out_4d9e30();
        process_graphics.request_scene(3);
        return 1;
    }
    reinterpret_cast<TaskInfo*>(process_stage_resource)->enable();
    if (native_scene_task_5c06a0) {
        static_cast<StageResourceOwner*>(native_scene_task_5c06a0)->begin_fade_out();
        process_stage_resource->begin_fade_in();
        game_flags.bits |= 0x1000u;
        current_front->clear_stage_handle();
    } else {
        game_flags.bits &= ~0x1000u;
        {
            bullet_controller(0)->reset_for_stage();
            player(0)->reset_initial_state();
            item_controller(0)->initialize_pool();
            enemy_controller(0)->retire_for_transition();
            laser_controller(0)->destroy_lasers();
            player_table().set_field_1ec(0);
            player_table().set_field_1f0(0);
        }
        if (native_scene_task_5c60fc)
            static_cast<TaskInfo*>(native_scene_task_5c60fc)->enable();
        EnemySpawn spawn;
        {
            const char* entry_name="main";
            enemy_controller(0)->create(entry_name,spawn,nullptr);
        }
        front_task()->enable();
        pause_task_4bd590()->enable();
        for (std::int32_t index=0; index<1; ++index) {
            hit_controller(0)->enable();
            player(0)->enable();
            static_cast<TaskInfo*>(bullet_controller(0))->enable();
            enemy_controller(0)->enable();
            item_controller(0)->enable();
            laser_controller(0)->enable();
            bomb_controller(0)->enable();
            item_reward_popup_queue(0)->enable();
            static_cast<TaskInfo*>(card(0))->enable();
            particle_effect_info_for_session_437520(0)->enable();
        }
        if (!session.field_70_is_two() && !(session.flags.bits >> 5 & 1u))
            process_graphics.play_front_dialogue_voice_4d9b50(0,current_stage_definition->voice_ids[0]);
        session.set_flag0(0);
        session.set_flag1(0);
        cancel_animation_handle(current_ascii->animation_handle);
        current_ascii->clear_loading_animation();
        cancel_animation_handle(process_graphics.title_transition_effect);
        weapon_stone_info(0)->enable();
        stone_menu_info()->enable();
    }
    return 0;
}

std::int32_t GameController::prepare_stage_frame() {
    if (game_flags.bits >> 12 & 1u) {
        game_flags.bits &= ~0x1000u;
        bullet_controller(0)->reset_for_stage();
        player(0)->reset_initial_state();
        item_controller(0)->initialize_pool();
        enemy_controller(0)->retire_for_transition();
        laser_controller(0)->destroy_lasers();
        static_cast<TaskInfo*>(native_scene_task_5c60fc)->enable();
        EnemySpawn spawn;
        enemy_controller(0)->create("main",spawn,nullptr);
        front_task()->enable();
        pause_task_4bd590()->enable();
        player(0)->enable();
        static_cast<TaskInfo*>(bullet_controller(0))->enable();
        enemy_controller(0)->enable();
        item_controller(0)->enable();
        laser_controller(0)->enable();
        particle_effect_info_for_session_437520(0)->enable();
        bomb_controller(0)->enable();
        item_reward_popup_queue(0)->enable();
        static_cast<TaskInfo*>(card(0))->enable();
        weapon_stone_info(0)->enable();
        stone_menu_info()->enable();
        process_graphics.stop_background_music();
        process_graphics.play_front_dialogue_voice_4d9b50(0,current_stage_definition->voice_ids[0]);
        current_ascii->clear_loading_animation();
        frame_timer=0;
    }
    return 0;
}

void StageResourceOwner::begin_fade_out() {
    screen_effect_priority(2,30,0,0,0,10);
    fade_timer=30;
    state_flags.hide_on_fade = 1;
}
void StageResourceOwner::begin_fade_in() {
    fade_timer=60;
    state_flags.fading = 1;
}
void FrontInf::clear_stage_handle() {
    cancel_animation_handle(handles_bc[0]);
}
void AsciiInf::clear_loading_animation() {
    cancel_animation_handle(loading_handle);
    loading_handle=0;
}
TaskInfo* front_task() { return current_front; }
TaskInfo* pause_task_4bd590() {
    return static_cast<TaskInfo*>(current_pause);
}

} // namespace th20
