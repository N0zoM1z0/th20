#include "ReplayRecords.hpp"
#include "PauseInf.hpp"
#include "GameController.hpp"
#include "Session.hpp"
#include "ProgressSaveManager.hpp"
#include "StageDefinition.hpp"
#include "Graphics.hpp"
#include "GraphicsPasses.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "NativeWindowFrameClockView.hpp"
#include "NativeCardFinishViews.hpp"
#include "NativeSoundCommandArrayView.hpp"
#include "NativeScreenShakeChannels.hpp"
#include "ClockScalar.hpp"
#include "SoundInf.hpp"
#include "Player.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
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

std::int32_t loading_mode();
std::int32_t native_new_game_state();

std::int32_t delay_before_loading() { return native_new_game_state() == 0 ? 1 : 0; }

void GameController::set_flag_23(std::uint32_t value) {
    game_flags.flag23.bit23 = value;
}
Player* create_player(std::int32_t index);
class StageResourceOwner;

StageResourceOwner* create_stage_resource(const char* filename, std::int32_t index);
BulletController* create_bullet_controller(std::int32_t index);
void create_task_514240();
EnemyController* create_enemy_controller(std::int32_t index, const char* filename);
std::int32_t __cdecl game_update_callback(void* owner);
std::int32_t __cdecl game_draw_callback(void* owner);
void __fastcall interrupt_animation_mode2(Animation* animation);

extern std::uint32_t native_renderer_async_mode_5c5888;
std::int32_t initial_session_78[6] = {5, 5, 5, 5, 0, 0};
std::int32_t initial_table_218[6] = {10000, 10000, 10000, 10000, 10000, 100000};
std::int32_t initial_table_21c[6] = {200000, 500000, 700000, 1000000, 500000, 1000000};
extern std::int32_t native_starting_mode_5afcfc;
extern char native_replay_filename_5c4b20[256];

std::int32_t GameController::load() {
    const char* background_filename;

    native_frame_device_5c4a00->reset_time_slot(0);
    load_stage = 0;
    clear_flag_6();
    ++load_stage;
    game_flags.bits |= 4u;
    // Read the signed field at +0x18 of the first 0x28-byte renderer slot.
    // Only the observed byte stride and field are modeled here.
    while (*reinterpret_cast<const std::int32_t*>(
        reinterpret_cast<const std::uint8_t(*)[0x28]>(current_animation_pool)[0] + 0x18) >= 0) {
        if ((native_renderer_async_mode_5c5888 >> 5 & 3u) != 0) goto failed;
        Sleep(1);
    }
    if (delay_before_loading()) Sleep(60);
    process_graphics.surface_sprite_0->interrupt(2);
    process_graphics.surface_sprite_0->update();
    default_timer_clock.set(1.0f);
    current_game_controller->game_flags.bits &= ~0x80u;
    current_game_controller->game_flags.bits &= ~0x40u;
    set_flag_23(0);
    player_table().set_field_1ec(0);
    player_table().set_field_1f0(0);

    player_record(0)->set_field_1c(progress_save_manager_5c6108->configuration_choice(
        0, player_record(0)->field_08_value()));
    player_record(0)->set_field_24(progress_save_manager_5c6108->configuration_choice(
        1, player_record(0)->field_08_value()));
    player_record(0)->set_field_20(progress_save_manager_5c6108->configuration_choice(
        2, player_record(0)->field_08_value()));
    player_record(0)->set_field_28(progress_save_manager_5c6108->configuration_choice(
        3, player_record(0)->field_08_value()));
    player_record(0)->set_field_0c(progress_save_manager_5c6108->configuration_choice(
        0, player_record(0)->field_08_value()));
    player_record(0)->set_field_14(progress_save_manager_5c6108->configuration_choice(
        1, player_record(0)->field_08_value()));
    player_record(0)->set_field_10(progress_save_manager_5c6108->configuration_choice(
        2, player_record(0)->field_08_value()));
    player_record(0)->set_field_18(progress_save_manager_5c6108->configuration_choice(
        3, player_record(0)->field_08_value()));
    weapon_stone_info(0)->configure_from_record(player_record(0)->field_08_value());
    session.context(0).set_player_record(&player_table().player(0));

    if (loading_mode()) {
        session.field_78 = initial_session_78[session.mode()];
        session.set_field_1f8(current_stage_definition->stage);
        player_table().reset_for_load();
        if (session.clamped_field_1f4() == 7 && session.mode() < 4)
            session.set_mode(4);
        if (session.field_70_is_two()) {
            session.set_field_60(reinterpret_cast<ProgressSpell*>(
                reinterpret_cast<NativeSpellRecordArrayView*>(
                    &progress_save_manager_5c6108->profile(session.primary_profile_kind(),
                        progress_save_manager_5c6108->configuration_choice(0, session.primary_profile_kind()))->spells)
                    ->record_486e10(session.clamped_field_204()))->field_d8);
            session.set_field_68(0);
        } else if (session.field_70_nonzero()) {
            session.set_field_60(progress_save_manager_5c6108->profile(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(0, session.primary_profile_kind()))
                ->practice[session.mode()][session.clamped_field_1f4() - 1].score);
            session.set_field_68(0);
        } else {
            session.set_field_60(progress_save_manager_5c6108->profile(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(0, session.primary_profile_kind()))
                ->scores[session.mode()][0].score);
            session.set_field_68(static_cast<std::int8_t>(progress_save_manager_5c6108
                ->primary_profile()->scores[session.mode()][0].continues));
        }
        if (!session.flag4_value()) session.set_continue_count(0);
        {
            player_record(0)->set_field_e4(0);
            session.set_primary_score(0);
            session.table.reset_for_load();
            player_record(0)->set_field_4c(0);
        }
        session.table.set_field_218(initial_table_218[session.mode()] * 100);
        session.table.set_field_21c(initial_table_21c[session.mode()] * 100);
        session.table.set_scaled_field_214(static_cast<float>(session.table.field_218_value()) / 100.0f);
        if (session.field_70_is_two()) {
            player_record(0)->set_field_bc(7);
            player_record(0)->set_field_d8(7);
            player_record(0)->set_field_b8(0);
            player_record(0)->set_field_cc_clamped(0);
        } else if (!session.field_70_nonzero()) {
            player_record(0)->set_field_bc(7);
            player_record(0)->set_field_d8(7);
            player_record(0)->set_field_b8(2);
            player_record(0)->set_field_cc_clamped(2);
        } else {
            if (session.field_74 == 0) {
                player_record(0)->set_field_bc(7);
                player_record(0)->set_field_d8(7);
                player_record(0)->set_field_b8(7);
            } else {
                player_record(0)->set_field_b8(session.field_74 - 1);
                player_record(0)->set_field_bc(7);
            }
        }
        if (!create_player(0)) goto failed;
        if (session.field_70_is_two())
            player_record(0)->set_field_30(player_record(0)->starting_power() * 4);
        else if (session.clamped_field_1f4() <= 1)
            player_record(0)->set_field_30(player_record(0)->starting_power());
        else if (session.clamped_field_1f4() == 7)
            player_record(0)->set_field_30(player_record(0)->starting_power());
        else
            player_record(0)->set_field_30(player_record(0)->starting_power() * 4);
        session.clear_flag3();
        if (!restart() && native_starting_mode_5afcfc < 0 &&
            static_cast<std::int32_t>(progress_save_manager_5c6108->primary_profile()->field_76a8) < 9999999)
            ++progress_save_manager_5c6108->primary_profile()->field_76a8;
    } else {
        if (session.current_score() > session.field_60_value())
            session.set_field_60(session.current_score());
    }

    update_node = register_update_disabled(19, game_update_callback, this);
    draw_node = register_draw_disabled(2, game_draw_callback, this);
    configuration = process_graphics.configuration;
    session.set_stage(current_stage_definition->stage);
    background_filename = current_stage_definition->background_file;
    if (current_stage_definition->stage == 4) {
        switch (player_record(0)->field_0c_value()) {
        case 0:
        case 1: background_filename = "st04b.std"; break;
        case 2:
        case 3: background_filename = "st04d.std"; break;
        case 4:
        case 5: background_filename = "st04c.std"; break;
        case 6:
        case 7: background_filename = "st04a.std"; break;
        }
    }
    if (!session.flag2_value()) {
        if (!create_replay(restart_mode, native_replay_filename_5c4b20)) goto failed;
        if (!create_stage_resource(background_filename, 0)) goto failed;
        if (!create_front_controller()) goto failed;
        if (!create_bullet_controller(0)) goto failed;
        if (!create_item_controller(0)) goto failed;
        if (!create_laser_controller(0)) goto failed;
        if (!create_pause()) goto failed;
        if (!create_item_reward_popup_queue(0)) goto failed;
        create_task_514240();
    } else {
        current_replay_record->begin_stage();
        current_front->load_stage_resources();
        if (!create_stage_resource(background_filename, 0)) goto failed;
    }
    if (!session.flag0_value() && !session.flag4_value()) {
        if (!create_enemy_controller(0, current_stage_definition->ecl_file)) goto failed;
    } else {
        enemy_controller(0)->reset_for_stage(current_stage_definition->ecl_file);
    }
    if (!create_bomb_controller(0)) goto failed;
    if (!create_card(0)) goto failed;
    progress_save_manager_5c6108->commit();
    if (!(session.flags.bits >> 5 & 1u)) {
        if (!session.field_70_is_two()) process_graphics.stop_background_music();
        process_graphics.preload_stage_music(0, current_stage_definition->music_paths[0]);
        process_graphics.preload_stage_music(1, current_stage_definition->music_paths[1]);
    }
    native_frame_device_5c4a00->set_time_30(0.0);
    native_frame_device_5c4a00->set_time_28(0.0);
    frame_timer = 0;
    while (reinterpret_cast<NativeSoundCommandArrayView*>(&process_sound.commands)->operator[](0).type)
        Sleep(16);
    particle_effect_info_for_session_437520(0)->wait_until_ready();
    player(0)->rebuild_option_animations(-1);
    field_f4 = 60;
    process_graphics.finish_load();
    game_flags.bits &= ~4u;
    session.set_flag0(0);
    session.set_flag2(0);
    session.set_flag4(0);
    process_graphics.worker_0.close_and_detach();
    native_screen_stopped_5ba518 = 0;
    graphics_scene_draw_hook = nullptr;
    graphics_overlay_draw_hook = nullptr;
    interrupt_animation_mode2(process_graphics.surface_sprite_0);
    interrupt_animation_mode2(process_graphics.surface_sprite_1);
    interrupt_animation_mode2(process_graphics.surface_sprite_2);
    interrupt_animation_mode2(process_graphics.surface_sprite_3);
    if (!current_game_controller->restart() && !session.field_70_nonzero())
        progress_save_manager_5c6108->primary_profile()
            ->practice[session.mode()][session.clamped_field_1f4() - 1].field_09 = 1;
    session.capture_load_time();
    static_cast<TaskInfo*>(this)->enable();
    return 0;

failed:
    game_flags.bits |= 8u;
    process_graphics.fail_load();
    process_graphics.worker_0.close_and_detach();
    static_cast<TaskInfo*>(this)->enable();
    return -1;
}

} // namespace th20
