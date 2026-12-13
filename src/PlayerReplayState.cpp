#include "Player.hpp"

namespace th20 {
extern const float native_128;

void Player::restore_replay_position(const IntPoint& value) {
    fixed_position = value;
    position.x = static_cast<float>(fixed_position.x) / native_128;
    position.y = static_cast<float>(fixed_position.y) / native_128;
    set_option_field_fc(1);
}

bool Player::restore_replay_focus(bool value) {
    focused = value;
    return value;
}

void Player::reset_position_history() {
    for (std::uint32_t i = 0; i < 33; ++i)
        points_20fc.at(i) = fixed_position_ref();
}
} // namespace th20
