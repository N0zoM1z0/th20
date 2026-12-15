#include "PlayerRecord.hpp"
#include <algorithm>

namespace th20 {
std::int32_t PlayerRecord::clamped_weapon_gauge() {
    weapon_gauge=std::clamp(weapon_gauge,0,500);
    return weapon_gauge;
}
std::int32_t PlayerRecord::clamped_weapon_gauge_max() {
    weapon_gauge_max=std::clamp(weapon_gauge_max,100,500);
    return weapon_gauge_max;
}
std::int32_t PlayerRecord::clamped_weapon_phase_length() {
    weapon_phase_length = std::clamp(weapon_phase_length, 1, 100);
    return weapon_phase_length;
}
std::int32_t PlayerRecord::stone_gauge_limit() {
    return 5000;
}
void PlayerRecord::add_weapon_gauge(std::int32_t amount) {
    weapon_gauge+=amount;
    weapon_gauge=std::clamp(weapon_gauge,0,500);
}
std::uint8_t PlayerRecord::item_gauge_bonus_enabled_value() { return item_gauge_bonus_enabled; }
}
