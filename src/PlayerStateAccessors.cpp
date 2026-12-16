// Accessors used by the Player state frame.
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "GameController.hpp"
#include "InputState.hpp"
#include "PlayerRecord.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "HudGauge.hpp"
#include <algorithm>

namespace th20 {
} // namespace th20

using namespace th20;

std::int32_t PlayerInf::state_value() const { return state; }
void PlayerInf::set_state_value(std::int32_t value) { state = value; }

void PlayerInf::revive_after_bomb() {
    state_timer = 60;
    set_state_value(player_state::normal);
}

float PlayerInf::direction_from(const FVector& target) {
    const float dx = target.x - position_ref().x;
    const float dy = target.y - position_ref().y;
    if (dy == constants::zero && dx == constants::zero) return constants::pi / constants::two;
    return scalar_math::arctangent(dy, dx);
}

void PlayerInf::set_position_xy(float x, float y) {
    fixed_position.x = static_cast<std::int32_t>(x * constants::one_hundred_twenty_eight);
    fixed_position.y = static_cast<std::int32_t>(y * constants::one_hundred_twenty_eight);
    position.x = static_cast<float>(fixed_position.x) / constants::one_hundred_twenty_eight;
    position.y = static_cast<float>(fixed_position.y) / constants::one_hundred_twenty_eight;
    set_option_snap_frames(1);
}

std::uint32_t PlayerInf::clock_accelerated() const { return (entity_flags.bits >> player_flag::clock_accelerated_bit) & 1u; }

float PlayerInf::motion_scale_value() const { return movement_scale; }

void PlayerInf::set_extra_motion(const FVector& value) { extra_motion = value; }

namespace th20 {
std::uint32_t GameInf::combat_frozen() const { return (game_flags.bits >> game_flag::combat_frozen_bit) & 1u; }
std::uint32_t InputButtonState::replay_pressed_bits(std::uint32_t mask) const {
    return replay_pressed & mask;
}
std::int32_t PlayerRecord::consume_power(std::int32_t amount) {
    if (power <= power_per_level) return false;
    power -= amount;
    if (power < power_per_level) power = power_per_level;
    return (power + amount) / power_per_level != power / power_per_level;
}
std::int32_t PlayerRecord::clamped_default_bombs() {
    default_bombs = std::clamp(default_bombs, 2, 10);
    return default_bombs;
}
void PlayerRecord::set_bombs(std::int32_t value) {
    bombs = value;
    if (bombs < 0) bombs = 0;
    if (bombs > clamped_max_bombs()) bombs = clamped_max_bombs();
    if (current_front != nullptr)
        current_front->update_bomb_icons(
            clamped_bombs(), clamped_bomb_pieces(), clamped_max_bombs());
}
void Angle::to_vector(FVector& output, const FVector* offset, float length) {
    polar(output, value, length);
    if (offset != nullptr) output += *offset;
}
void SprtInf::set_secondary_color(std::uint32_t value) { base.secondary_color = value; }
} // namespace th20
