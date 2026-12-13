#include "PauseInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ClockScalar.hpp"
#include "DialogueText.hpp"
#include "FrontDialogueFieldViews.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "NativeWindowCaptureRenderer.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "SoundStream.hpp"
#include "TextLine.hpp"
#include <cstring>

namespace th20 {
extern std::uint32_t native_loading_flag_5b8858;
extern float native_texture_scale_5b8818;
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);

void Dialogue::resume_animation() {
    for (std::int32_t i = 0; i < 4; ++i) {
        portraits[i].set_flag0_recursively();
        portrait_overlays[i].set_flag0_recursively();
    }
    handle_54.set_flag0_recursively();
    handle_58.set_flag0_recursively();
    handle_5c.set_flag0_recursively();
    handle_60.set_flag0_recursively();
    handle_64.set_flag0_recursively();
    handle_68.set_flag0_recursively();
    handle_70.set_flag0_recursively();
    handle_6c.set_flag0_recursively();
}

} // namespace th20

using namespace th20;

void PauseInf::finish_pause() {
    session.capture_load_time();
    current_game_controller->game_flags.bits &= ~0x10u;
    default_timer_clock.set(saved_game_speed);
    if (current_front->has_dialogue()) current_front->dialogue_value()->resume_animation();
    current_front->resume_animation();
    native_loading_flag_5b8858 = saved_loading_flag;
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
    if (current_game_controller->restart_mode == 1) {
        process_graphics.request_scene(4);
    } else {
        change_mode(2);
        change_substate(2);
        current_game_controller->game_flags.bits |= 0x10u;
        process_sound.clear_effect_requests();
        process_sound.request_effect(14, 0);
        if (!session.field_70_is_two()) process_sound.queue_pause_music();
        while (process_sound.poll()) {}
        build_replay_result_panel();
        front_file = current_front->front_animation_file();
        if (!session.field_70_is_two()) {
            strcpy_s(saved_music_name, 256,
                reinterpret_cast<NativeSoundInfQueuedTrackView*>(&process_sound)->queued_track_name_4b8090());
            saved_music_time = process_sound.music_elapsed_seconds();
            process_graphics.preload_stage_music(0, "th128_08");
            process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
        }
        field_e0 = 0;
        saved_game_speed = default_timer_clock;
        default_timer_clock.set(1.0f);
        saved_loading_flag = native_loading_flag_5b8858;
        native_loading_flag_5b8858 = 1;
        pause_flags.practice = 0;
    }
}

void PauseInf::open_pause_menu() {
    session.commit_elapsed_play_time();
    change_mode(1);
    current_game_controller->game_flags.bits |= 0x10u;
    front_file = current_front->front_animation_file();
    { menu_animation.retire(); }
    if (current_game_controller->restart()) {
        menu_animation = front_file->spawn_flag4("front", 145, nullptr);
    } else {
        menu_animation = front_file->spawn_flag4("front", 144, nullptr);
    }
    cancel_animation_handle_mode3(menu_animation);
    process_sound.clear_effect_requests();
    process_sound.request_effect(14, 0);
    if (!session.field_70_is_two()) process_sound.queue_pause_music();
    while (process_sound.poll()) {}
    build_replay_result_panel();
    saved_game_speed = default_timer_clock;
    default_timer_clock.set(1.0f);
    saved_loading_flag = native_loading_flag_5b8858;
    native_loading_flag_5b8858 = 0;
    if (current_front->has_dialogue()) current_front->dialogue_value()->clear_replay_dialogue_handles();
    current_front->clear_replay_front_handle();
    current_front->clear_replay_front_panels();
    pause_flags.practice = 0;
}

void PauseInf::open_practice_result() {
    session.commit_elapsed_play_time();
    if (current_game_controller->restart_mode == 1) {
        process_graphics.request_scene(4);
    } else {
        current_game_controller->game_flags.bits |= 0x10u;
        change_mode(3);
        change_substate(3);
        if (session.field_70_is_two()) change_substate(5);
        if (!session.field_70_nonzero() && !session.field_70_is_two()) {
            secondary_animation = current_ascii->text_animation_file()->spawn_flag4("text", 87, nullptr);
            reinterpret_cast<NativeWindowCaptureRenderer*>(current_animation_pool)->queue_sprite_capture(
                secondary_animation, static_cast<std::int32_t>(32.0f * native_texture_scale_5b8818),
                static_cast<std::int32_t>(16.0f * native_texture_scale_5b8818),
                static_cast<std::int32_t>(384.0f * native_texture_scale_5b8818),
                static_cast<std::int32_t>(448.0f * native_texture_scale_5b8818));
        }
        front_file = current_front->front_animation_file();
        field_e0 = 1;
        saved_game_speed = default_timer_clock;
        default_timer_clock.set(1.0f);
        saved_loading_flag = native_loading_flag_5b8858;
        native_loading_flag_5b8858 = 1;
        if (current_front->has_dialogue()) current_front->dialogue_value()->clear_replay_dialogue_handles();
        current_front->clear_replay_front_handle();
        pause_flags.practice = 1;
    }
}

std::int32_t PauseInf::hud_hidden_value() { return mode; }

namespace th20 {

std::int32_t NativeWindowCaptureRenderer::queue_sprite_capture(AnimationHandle handle, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height) {
    auto* animation = handle.resolve();
    auto* sprite = animation->sprite_data();
    const auto dest_height = static_cast<std::int32_t>(sprite->extent_48);
    const auto dest_width = static_cast<std::int32_t>(sprite->extent_4c);
    const auto dest_y = static_cast<std::int32_t>(sprite->top);
    const auto dest_x = static_cast<std::int32_t>(sprite->left);
    return queue_capture(animation->base.field_1c, animation->sprite_texture_index(), x, y, width, height,
        dest_x, dest_y, dest_width, dest_height);
}

std::int32_t NativeWindowCaptureRenderer::queue_capture(std::int32_t file, std::int32_t texture,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::int32_t dest_x, std::int32_t dest_y, std::int32_t dest_width, std::int32_t dest_height) {
    for (std::int32_t i = 0; i < 4; ++i) {
        if (pending[i].file_index >= 0) continue;
        pending[i].file_index = file;
        pending[i].texture_index = texture;
        pending[i].src_left = x;
        pending[i].src_top = y;
        pending[i].src_width = width;
        pending[i].src_height = height;
        pending[i].dest_left = dest_x;
        pending[i].dest_top = dest_y;
        pending[i].dest_width = dest_width;
        pending[i].dest_height = dest_height;
        break;
    }
    return 0;
}
} // namespace th20
