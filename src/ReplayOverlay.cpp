#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "TextLine.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include <algorithm>

namespace th20 {

extern InputButtonState* process_input_views[4];

std::int32_t PlayerTable::clamped_field_1f0() {
    field_1f0 = std::clamp(field_1f0, 0, 999999999);
    return field_1f0;
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::update_overlay() {
    if (!current_game_controller) return 1;
    if (replay_mode == 1) {
        if ((!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->current_bits(0x200) : 0) ||
            (!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->current_bits(1) : 0)) {
            field_14 = 1;
            if (field_250 % 8 != 0) return 6;
        } else {
            if (field_14 != 0)
                process_sound.seek_music(static_cast<double>(player_table().clamped_field_1f0() - 8) / 60.0);
            field_14 = 0;
        }
    }
    return 1;
}


std::int32_t ReplayInf::draw_overlay() {
    if (!current_game_controller) return 1;
    if (replay_mode == 0) {
        // No playback-rate indicator while recording.
    } else if (replay_mode == 1) {
        Vector3 position(383.0f, 450.0f, 0.0f);
        current_ascii->set_color(static_cast<float>(field_24c) < 30.0f ? 0xff5050ffu :
            static_cast<float>(field_24c) < 50.0f ? 0xffa0a0ffu : 0xffffffffu);
        current_ascii->render_format(position, "%3d", field_24c);
        current_ascii->set_color(0xffffffffu);
    }
    return 1;
}
