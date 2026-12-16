#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "ReplayRecords.hpp"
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
#include "ParticleEffectInfoLookup.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemResourceOwners.hpp"
#include "TextLine.hpp"
#include "StageDefinition.hpp"
#include "CardFinish.hpp"
#include "ScreenInf.hpp"

namespace th20 {

extern void* secondary_stage_background;
TaskInf* front_task();
TaskInf* pause_task();

std::int32_t GameInf::initialize_first_frame() {
    game_flags.bits |= game_flag::stage_in_progress;
    if (game_flags.bits >> game_flag::load_failed_bit & 1u) {
        process_graphics.bail_out();
        process_graphics.request_scene(scene::quit);
        return 1;
    }
    reinterpret_cast<TaskInf*>(process_stage_resource)->enable();
    if (secondary_stage_background) {
        static_cast<BackGroundInf*>(secondary_stage_background)->begin_fade_out();
        process_stage_resource->begin_fade_in();
        game_flags.bits |= game_flag::stage_reset_deferred;
        current_front->clear_stage_handle();
    } else {
        game_flags.bits &= ~game_flag::stage_reset_deferred;
        {
            bullet_controller(0)->reset_for_stage();
            player(0)->reset_initial_state();
            item_controller(0)->initialize_pool();
            enemy_controller(0)->retire_for_transition();
            laser_controller(0)->destroy_lasers();
            player_table().set_stage_frames(0);
            player_table().set_music_frames(0);
        }
        if (current_replay_record)
            static_cast<TaskInf*>(current_replay_record)->enable();
        EnemySpawn spawn;
        {
            const char* entry_name="main";
            enemy_controller(0)->create(entry_name,spawn,nullptr);
        }
        front_task()->enable();
        pause_task()->enable();
        for (std::int32_t index=0; index<1; ++index) {
            hit_controller(0)->enable();
            player(0)->enable();
            static_cast<TaskInf*>(bullet_controller(0))->enable();
            enemy_controller(0)->enable();
            item_controller(0)->enable();
            laser_controller(0)->enable();
            bomb_controller(0)->enable();
            item_reward_popup_queue(0)->enable();
            static_cast<TaskInf*>(card(0))->enable();
            particle_effect_info_for_session(0)->enable();
        }
        if (!session.is_spell_practice() && !(session.flags.bits >> session_flag::demo_playing_bit & 1u))
            process_graphics.play_front_dialogue_voice(0,current_stage_definition->voice_ids[0]);
        session.set_stage_restart(0);
        session.set_unused_restart_flag(0);
        cancel_animation_handle(current_ascii->animation_handle);
        current_ascii->clear_loading_animation();
        cancel_animation_handle(process_graphics.title_transition_effect);
        weapon_stone_info(0)->enable();
        stone_menu_info()->enable();
    }
    return 0;
}

std::int32_t GameInf::prepare_stage_frame() {
    if (game_flags.bits >> game_flag::stage_reset_deferred_bit & 1u) {
        game_flags.bits &= ~game_flag::stage_reset_deferred;
        bullet_controller(0)->reset_for_stage();
        player(0)->reset_initial_state();
        item_controller(0)->initialize_pool();
        enemy_controller(0)->retire_for_transition();
        laser_controller(0)->destroy_lasers();
        static_cast<TaskInf*>(current_replay_record)->enable();
        EnemySpawn spawn;
        enemy_controller(0)->create("main",spawn,nullptr);
        front_task()->enable();
        pause_task()->enable();
        player(0)->enable();
        static_cast<TaskInf*>(bullet_controller(0))->enable();
        enemy_controller(0)->enable();
        item_controller(0)->enable();
        laser_controller(0)->enable();
        particle_effect_info_for_session(0)->enable();
        bomb_controller(0)->enable();
        item_reward_popup_queue(0)->enable();
        static_cast<TaskInf*>(card(0))->enable();
        weapon_stone_info(0)->enable();
        stone_menu_info()->enable();
        process_graphics.stop_background_music();
        process_graphics.play_front_dialogue_voice(0,current_stage_definition->voice_ids[0]);
        current_ascii->clear_loading_animation();
        frame_timer=0;
    }
    return 0;
}

void BackGroundInf::begin_fade_out() {
    screen_effect_priority(screen_effect::fade_in,30,0,0,0,draw_priority::renderer_group_3);
    fade_timer=30;
    state_flags.hide_on_fade = 1;
}
void BackGroundInf::begin_fade_in() {
    fade_timer=60;
    state_flags.fading = 1;
}
void FrontInf::clear_stage_handle() {
    cancel_animation_handle(result_banner_handles[0]);
}
void AsciiInf::clear_loading_animation() {
    cancel_animation_handle(loading_handle);
    loading_handle=0;
}
TaskInf* front_task() { return current_front; }
TaskInf* pause_task() {
    return static_cast<TaskInf*>(current_pause);
}

} // namespace th20
