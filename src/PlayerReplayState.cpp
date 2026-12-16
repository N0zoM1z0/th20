#include "Player.hpp"

namespace th20 {

} // namespace th20

using namespace th20;

void PlayerInf::restore_replay_position(const IntPoint& value) {
    fixed_position = value;
    position.x = static_cast<float>(fixed_position.x) / 128.0f;
    position.y = static_cast<float>(fixed_position.y) / 128.0f;
    set_option_snap_frames(1);
}

bool PlayerInf::restore_replay_focus(bool value) {
    focused = value;
    return value;
}

void PlayerInf::reset_position_history() {
    for (std::uint32_t i = 0; i < 33; ++i)
        position_history.at(i) = fixed_position_ref();
}
