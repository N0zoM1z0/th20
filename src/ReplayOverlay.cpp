#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "TextLine.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include <algorithm>

namespace th20 {

extern InputButtonState* process_input_views[4];

std::int32_t PlayerTable::clamped_music_frames() {
    music_frames = std::clamp(music_frames, 0, 999999999);
    return music_frames;
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::update_overlay() {
    if (!current_game_controller) return chain_action::continue_chain;
    if (replay_mode == replay_mode::playback) {
        if ((!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->current_bits(input_button::skip) : 0) ||
            (!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->current_bits(input_button::shot) : 0)) {
            fast_forwarding = 1;
            if (frame_count % 8 != 0) return chain_action::restart_chain;
        } else {
            if (fast_forwarding != 0)
                process_sound.seek_music(static_cast<double>(player_table().clamped_music_frames() - 8) / 60.0);
            fast_forwarding = 0;
        }
    }
    return chain_action::continue_chain;
}


std::int32_t ReplayInf::draw_overlay() {
    if (!current_game_controller) return chain_action::continue_chain;
    if (replay_mode == replay_mode::recording) {
        // No playback-rate indicator while recording.
    } else if (replay_mode == replay_mode::playback) {
        FVector position(383.0f, 450.0f, 0.0f);
        current_ascii->set_color(static_cast<float>(recorded_fps) < 30.0f ? 0xff5050ffu :
            static_cast<float>(recorded_fps) < 50.0f ? 0xffa0a0ffu : 0xffffffffu);
        current_ascii->render_format(position, "%3d", recorded_fps);
        current_ascii->set_color(0xffffffffu);
    }
    return chain_action::continue_chain;
}
