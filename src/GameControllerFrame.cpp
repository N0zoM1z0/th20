#include "AnimationProtocol.hpp"
#include "EclProtocol.hpp"
#include "SystemProtocol.hpp"
#include "WindowState.hpp"
#include "GameController.hpp"
#include "Session.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "StageResource.hpp"
#include "FrontInfDialogueCommand.hpp"
#include "ScreenInf.hpp"
#include "ScreenShakeChannels.hpp"
#include "InputState.hpp"
#include <algorithm>

namespace th20 {

extern InputButtonState* process_input_views[4];
extern void* secondary_stage_background;
void release_scene_task(void* task);

std::int32_t GameInf::update() {
    ++load_stage;
    player_table().add_music_frames(1);
    if (process_graphics.flags.shutdown_request != 0) return chain_action::remove;
    if (stage_finish_requested()) {
        if (game_flags.bits >> game_flag::paused_bit & 1u) return chain_action::break_chain;
        ++finish_frames;
        if (replay_mode_value() != replay_mode::recording && finish_frames == 120)
            current_pause->open_replay_result();
        if (replay_mode_value() == replay_mode::recording && finish_frames == 180)
            screen_effect_priority(screen_effect::fade_in_clipped,60,0,0,0,draw_priority::renderer_group_36);
        if (replay_mode_value() == replay_mode::recording && static_cast<std::int32_t>(finish_frames) >= 240) {
            if (session.mode() != difficulty::extra) process_graphics.request_scene(scene::ending);
            else process_graphics.request_scene(scene::title_score_entry);
        }
    }
    if (frame_timer.equals(0)) {
        if (initialize_first_frame()) return chain_action::continue_chain;
    } else if (frame_timer.equals(30)) {
        prepare_stage_frame();
    }
    if (secondary_stage_background && static_cast<BackGroundInf*>(secondary_stage_background)->hidden_value())
        release_scene_task(secondary_stage_background);
    if (frame_timer.equals(5)) window_state.present_sleep_profile = 2;
    if (game_flags.bits >> game_flag::loading_bit & 1u) {
        game_flags.bits |= game_flag::updated_while_loading;
        return chain_action::continue_chain;
    }
    if (session.flags.bits >> session_flag::demo_playing_bit & 1u) {
        // Channel zero keeps the even/odd input-mode guard.
        std::uint32_t input;
        if (!(((0 & 1) == 1) || !process_input_views[0]))
            input = process_input_views[0]->current_bits(input_button::any_menu_button);
        else input = 0;
        if (input || (game_flags.bits >> game_flag::paused_bit & 1u) ||
            (game_flags.bits >> game_flag::gameplay_halted_bit & 1u) || (game_flags.bits >> game_flag::stage_clearing_bit & 1u))
            process_graphics.request_scene(scene::title);
        if (frame_timer.equals(3540))
            screen_effect_priority(screen_effect::fade_in_clipped,60,0,0,0,draw_priority::screen_effect);
        else if (frame_timer.equals(3600))
            process_graphics.request_scene(scene::title);
    }
    current_front->advance_frame();
    if (game_flags.bits >> game_flag::paused_bit & 1u) return chain_action::break_chain;
    if (game_flags.bits >> game_flag::gameplay_halted_bit & 1u) return chain_action::break_chain;
    process_graphics.scene_surface_sprite->update();
    process_graphics.overlay_surface_sprite->update();
    process_graphics.front_surface_sprite->update();
    process_graphics.game_frame_sprite->update();
    player_record(0)->frame_hook();
    player_table().add_stage_frames(0);
    player_table().add_music_frames(0);
    if (screen_effect_cancel_frames != 0) --screen_effect_cancel_frames;
    frame_timer++;
    player_table().add_stage_frames(1);
    return chain_action::continue_chain;
}

std::int32_t GameInf::draw() {
    current_animation_pool->common_init();
    if (game_flags.bits >> game_flag::loading_bit & 1u) return chain_action::continue_chain;
    return chain_action::continue_chain;
}

std::int32_t __cdecl game_update_callback(void* owner) {
    return static_cast<GameInf*>(owner)->update();
}
std::int32_t __cdecl game_draw_callback(void* owner) {
    return static_cast<GameInf*>(owner)->draw();
}

std::uint8_t GameInf::stage_finish_requested() const {
    return game_flags.bits >> game_flag::stage_finish_requested_bit & 1u;
}
std::uint32_t BackGroundInf::hidden_value() const {
    return state_flags.hidden;
}

void PlayerTable::add_stage_frames(std::int32_t value) {
    stage_frames = static_cast<std::int32_t>(static_cast<std::uint32_t>(stage_frames) +
        static_cast<std::uint32_t>(value));
    stage_frames = std::clamp(stage_frames,0,999999999);
}
void PlayerTable::add_music_frames(std::int32_t value) {
    music_frames = static_cast<std::int32_t>(static_cast<std::uint32_t>(music_frames) +
        static_cast<std::uint32_t>(value));
    music_frames = std::clamp(music_frames,0,999999999);
}

// Empty frame hook.
void PlayerRecord::frame_hook() {}

void Graphics::request_scene(std::int32_t scene) {
    if (!flags.redirect_scene_requests) next_scene = scene;
    else next_scene = 2;
}

ScreenInf* screen_effect_priority(std::int32_t mode, std::uint32_t p1,
    std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::int32_t priority) {
    return screen_factory(mode,p1,p2,p3,p4,priority,0);
}

} // namespace th20
