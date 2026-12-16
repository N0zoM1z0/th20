#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "WindowState.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ClockScalar.hpp"
#include "DialogueText.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "SprtCtrlInf.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "SoundStream.hpp"
#include "TextLine.hpp"
#include <cstring>

namespace th20 {
void __fastcall interrupt_handle_label3(const SprtID& handle);

void MsgInf::resume_animation() {
    for (std::int32_t i = 0; i < 4; ++i) {
        portraits[i].enable_drawing_recursively();
        portrait_overlays[i].enable_drawing_recursively();
    }
    unspawned_speaker_handle.enable_drawing_recursively();
    first_line.enable_drawing_recursively();
    second_line.enable_drawing_recursively();
    first_ruby.enable_drawing_recursively();
    second_ruby.enable_drawing_recursively();
    boss_name_animation.enable_drawing_recursively();
    unspawned_pause_handle.enable_drawing_recursively();
    box.enable_drawing_recursively();
}

} // namespace th20

using namespace th20;

void PauseInf::finish_pause() {
    session.capture_load_time();
    current_game_controller->game_flags.bits &= ~game_flag::paused;
    default_timer_clock.set(saved_game_speed);
    if (current_front->has_dialogue()) current_front->dialogue_value()->resume_animation();
    current_front->resume_animation();
    window_state.present_sleep_profile = saved_present_sleep_profile;
}

namespace th20 {

double SoundInf::music_elapsed_seconds() {
    double time = stream->elapsed_seconds();
    return time;
}

} // namespace th20

using namespace th20;

void PauseInf::open_stage_result() {
    session.commit_elapsed_play_time();
    if (current_game_controller->replay_mode == replay_mode::playback) {
        process_graphics.request_scene(scene::title);
    } else {
        change_mode(pause_mode::game_over);
        change_substate(pause_menu_state::game_over_opening);
        current_game_controller->game_flags.bits |= game_flag::paused;
        process_sound.clear_effect_requests();
        process_sound.request_effect(sound_effect::pause, 0);
        if (!session.is_spell_practice()) process_sound.queue_pause_music();
        while (process_sound.poll()) {}
        build_replay_result_panel();
        front_file = current_front->front_animation_file();
        if (!session.is_spell_practice()) {
            strcpy_s(saved_music_name, 256,
                process_sound.queued_track_name());
            saved_music_time = process_sound.music_elapsed_seconds();
            process_graphics.preload_stage_music(0, "th128_08");
            process_graphics.play_front_dialogue_voice(0, 0);
        }
        stage_cleared = 0;
        saved_game_speed = default_timer_clock;
        default_timer_clock.set(1.0f);
        saved_present_sleep_profile = window_state.present_sleep_profile;
        window_state.present_sleep_profile = 1;
        pause_flags.practice = 0;
    }
}

void PauseInf::open_pause_menu() {
    session.commit_elapsed_play_time();
    change_mode(pause_mode::paused);
    current_game_controller->game_flags.bits |= game_flag::paused;
    front_file = current_front->front_animation_file();
    { menu_animation.retire(); }
    if (current_game_controller->replay_mode_value()) {
        menu_animation = front_file->spawn_secondary("front", 145, nullptr);
    } else {
        menu_animation = front_file->spawn_secondary("front", 144, nullptr);
    }
    interrupt_handle_label3(menu_animation);
    process_sound.clear_effect_requests();
    process_sound.request_effect(sound_effect::pause, 0);
    if (!session.is_spell_practice()) process_sound.queue_pause_music();
    while (process_sound.poll()) {}
    build_replay_result_panel();
    saved_game_speed = default_timer_clock;
    default_timer_clock.set(1.0f);
    saved_present_sleep_profile = window_state.present_sleep_profile;
    window_state.present_sleep_profile = 0;
    if (current_front->has_dialogue()) current_front->dialogue_value()->clear_replay_dialogue_handles();
    current_front->clear_replay_front_handle();
    current_front->clear_replay_front_panels();
    pause_flags.practice = 0;
}

void PauseInf::open_practice_result() {
    session.commit_elapsed_play_time();
    if (current_game_controller->replay_mode == replay_mode::playback) {
        process_graphics.request_scene(scene::title);
    } else {
        current_game_controller->game_flags.bits |= game_flag::paused;
        change_mode(pause_mode::clear_result);
        change_substate(pause_menu_state::clear_result_opening);
        if (session.is_spell_practice()) change_substate(pause_menu_state::spell_practice_result_opening);
        if (!session.is_practice() && !session.is_spell_practice()) {
            secondary_animation = current_ascii->text_animation_file()->spawn_secondary("text", 87, nullptr);
            current_animation_pool->queue_sprite_capture(
                secondary_animation, static_cast<std::int32_t>(32.0f * window_state.scale),
                static_cast<std::int32_t>(16.0f * window_state.scale),
                static_cast<std::int32_t>(384.0f * window_state.scale),
                static_cast<std::int32_t>(448.0f * window_state.scale));
        }
        front_file = current_front->front_animation_file();
        stage_cleared = 1;
        saved_game_speed = default_timer_clock;
        default_timer_clock.set(1.0f);
        saved_present_sleep_profile = window_state.present_sleep_profile;
        window_state.present_sleep_profile = 1;
        if (current_front->has_dialogue()) current_front->dialogue_value()->clear_replay_dialogue_handles();
        current_front->clear_replay_front_handle();
        pause_flags.practice = 1;
    }
}

std::int32_t PauseInf::hud_hidden_value() { return mode; }

namespace th20 {

std::int32_t SprtCtrlInf::queue_sprite_capture(SprtID handle, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height) {
    auto* animation = handle.resolve();
    auto* sprite = animation->sprite_data();
    const auto dest_height = static_cast<std::int32_t>(sprite->height);
    const auto dest_width = static_cast<std::int32_t>(sprite->width);
    const auto dest_y = static_cast<std::int32_t>(sprite->top);
    const auto dest_x = static_cast<std::int32_t>(sprite->left);
    return queue_capture(animation->base.sprite_file_id, animation->sprite_texture_index(), x, y, width, height,
        dest_x, dest_y, dest_width, dest_height);
}

std::int32_t SprtCtrlInf::queue_capture(std::int32_t file, std::int32_t texture,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::int32_t dest_x, std::int32_t dest_y, std::int32_t dest_width, std::int32_t dest_height) {
    for (std::int32_t i = 0; i < 4; ++i) {
        if (capture_requests[i].file_index >= 0) continue;
        {
            capture_requests[i].file_index = file;
            capture_requests[i].texture_index = texture;
            capture_requests[i].src_left = x;
            capture_requests[i].src_top = y;
            capture_requests[i].src_width = width;
            capture_requests[i].src_height = height;
            capture_requests[i].dest_left = dest_x;
            capture_requests[i].dest_top = dest_y;
            capture_requests[i].dest_width = dest_width;
            capture_requests[i].dest_height = dest_height;
            break;
        }
    }
    return 0;
}
} // namespace th20
