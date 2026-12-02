#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "DamageRegion.hpp"
#include <algorithm>
namespace th20 {
AnimationFile* Player::shot_animation_file() const { return shot_animation_file_value; }
PlayerOption* Player::shot_option(std::int32_t index) {
    return index >= 100 ? &secondary_options.at(index - 100) : &options.at(index);
}

std::int32_t PlayerRecord::clamped_field_9c() {
    field_9c = std::clamp(field_9c, 0, 100);
    return field_9c;
}
std::int32_t PlayerRecord::clamped_field_a0() {
    field_a0 = std::clamp(field_a0, 0, 100);
    return field_a0;
}
IntPoint& Player::option_previous_fixed(std::int32_t index) {
    return shot_option(index)->previous_fixed_position;
}
float Player::option_angle(std::int32_t index) {
    return static_cast<float>(shot_option(index)->direction_d4);
}
void PlayerShotController::set_group_shot(std::int32_t index, PlayerShot* shot) {
    counters_124e0[index] = shot;
}
bool PlayerShotController::reduced_shot_scale() {
    return flags_1255c.shot_scale_view.reduced_scale != 0;
}
void DamageRegion::set_value_b4(std::int32_t value) { value_b4 = value; }
void DamageRegion::set_value_90(std::int32_t value) { value_90 = value; }
}
