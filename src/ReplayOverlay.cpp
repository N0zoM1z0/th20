#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "TextLine.hpp"

namespace th20 {

std::int32_t ReplayRecord::draw_overlay() {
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
} // namespace th20
