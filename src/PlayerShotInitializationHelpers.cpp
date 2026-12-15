#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "DamageRegion.hpp"
#include <algorithm>
using namespace th20;

SprtGroupInf* PlayerInf::shot_animation_file() const { return shot_animation_file_value; }

PlayerOption* PlayerInf::shot_option(std::int32_t index) {
    return index >= 100 ? &secondary_options.at(index - 100) : &options.at(index);
}

namespace th20 {

std::int32_t PlayerRecord::clamped_focused_shot_damage_bonus() {
    focused_shot_damage_bonus = std::clamp(focused_shot_damage_bonus, 0, 100);
    return focused_shot_damage_bonus;
}
std::int32_t PlayerRecord::clamped_unfocused_shot_damage_bonus() {
    unfocused_shot_damage_bonus = std::clamp(unfocused_shot_damage_bonus, 0, 100);
    return unfocused_shot_damage_bonus;
}
} // namespace th20

using namespace th20;

IntPoint& PlayerInf::option_previous_fixed(std::int32_t index) {
    return shot_option(index)->previous_fixed_position;
}

float PlayerInf::option_angle(std::int32_t index) {
    return static_cast<float>(shot_option(index)->orbit_angle);
}

namespace th20 {
void PlayerShotController::set_group_shot(std::int32_t index, ShotInf* shot) {
    group_shots[index] = shot;
}
bool PlayerShotController::reduced_shot_scale() {
    return flags_1255c.shot_scale_view.reduced_scale != 0;
}
void HitInf::set_callback_index(std::int32_t value) { callback_index = value; }
void HitInf::set_shot_id(std::int32_t value) { shot_id = value; }
}
