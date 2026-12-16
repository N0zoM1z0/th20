#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "WindowState.hpp"
#include "ReplayRecords.hpp"
#include "HudGauge.hpp"
#include "DialogueText.hpp"
#include "SoundInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ClockScalar.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "TextLine.hpp"

namespace th20 {
void __fastcall interrupt_handle_label3(const SprtID& handle);

void SoundInf::queue_pause_music() {
    enqueue(6, 0, "Pause");
}

} // namespace th20

using namespace th20;

void ReplayInf::mark_playback_stopped() {
    replay_flags.bits |= replay_flag::stopped;
}

namespace th20 {

void FrontInf::clear_replay_front_handle() {
    tally_animation.disable_drawing_recursively();
}

void FrontInf::clear_replay_front_panels() {
    (timer_digits[0])->disable_drawing_recursively();
    (timer_digits[1])->disable_drawing_recursively();
}

void MsgInf::clear_replay_dialogue_handles() {
    for (std::int32_t i = 0; i < 4; ++i) {
        portraits[i].disable_drawing_recursively();
        portrait_overlays[i].disable_drawing_recursively();
    }
    unspawned_speaker_handle.disable_drawing_recursively();
    first_line.disable_drawing_recursively();
    second_line.disable_drawing_recursively();
    first_ruby.disable_drawing_recursively();
    second_ruby.disable_drawing_recursively();
    boss_name_animation.disable_drawing_recursively();
    unspawned_pause_handle.disable_drawing_recursively();
    box.disable_drawing_recursively();
}

} // namespace th20

using namespace th20;

void PauseInf::open_replay_result() {
    if (current_replay_record->playback_stopped()) return;
    change_mode(pause_mode::paused);
    change_substate(pause_menu_state::replay_end_opening);
    current_game_controller->game_flags.bits = current_game_controller->game_flags.bits | game_flag::paused;
    build_replay_result_panel();
    front_file = current_front->front_animation_file();
    { menu_animation.retire(); }
    menu_animation = front_file->spawn_secondary("front", 146, nullptr);
    interrupt_handle_label3(menu_animation);
    process_sound.clear_effect_requests();
    process_sound.queue_pause_music();
    saved_game_speed = default_timer_clock;
    default_timer_clock.set(1.0f);
    saved_present_sleep_profile = window_state.present_sleep_profile;
    window_state.present_sleep_profile = 0;
    if (current_front->has_dialogue()) current_front->dialogue_value()->clear_replay_dialogue_handles();
    current_front->clear_replay_front_handle();
    current_front->clear_replay_front_panels();
    pause_flags.practice = 0;
    current_replay_record->mark_playback_stopped();
}

namespace th20 {

std::uint32_t SprtGroupInf::file_index() { return id; }

std::uint32_t SprtInf::sprite_texture_index() {
    return animation_file()->sprite(base.sprite_index)->texture_index;
}

} // namespace th20

using namespace th20;

void PauseInf::build_replay_result_panel() {
    { secondary_animation.retire(); }
    secondary_animation = current_ascii->text_animation_file()->spawn_secondary("text", 87, nullptr);
    auto* animation = secondary_animation.resolve();
    auto* sprite = animation->sprite_data();
    const RECT destination{
        static_cast<LONG>(sprite->left), static_cast<LONG>(sprite->top),
        static_cast<LONG>(sprite->left + sprite->width - 1.0f),
        static_cast<LONG>(sprite->top + sprite->height - 1.0f),
    };
    const auto& view = process_graphics.viewports[1];
    const RECT source{
        static_cast<LONG>(view.adjusted_viewport.x), static_cast<LONG>(view.adjusted_viewport.y),
        static_cast<LONG>(view.adjusted_viewport.x + view.adjusted_viewport.width),
        static_cast<LONG>(view.adjusted_viewport.y + view.adjusted_viewport.height),
    };
    current_animation_pool->blit_surface_effect(
        current_ascii->text_animation_file()->file_index(), animation->sprite_texture_index(),
        static_cast<IDirect3DSurface9*>(process_graphics.overlay_target), &destination, &source, 1);
}
