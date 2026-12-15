#include "PlayerRecord.hpp"
#include "NativeCardFinishViews.hpp"
#include "HudGauge.hpp"
#include <algorithm>
namespace th20 {
std::int32_t PlayerRecord::clamped_point_item_value() {
    point_item_value=std::clamp(point_item_value,10000,1000000);
    return point_item_value;
}
std::int32_t PlayerRecord::clamped_point_value_bonus() {
    point_value_bonus=std::clamp(point_value_bonus,0,1000000);
    return point_value_bonus;
}
std::int32_t PlayerRecord::clamped_point_value_bonus_scale() {
    point_value_bonus_scale=std::clamp(point_value_bonus_scale,5000,10000);
    return point_value_bonus_scale;
}
void PlayerRecord::add_point_items_collected(std::int32_t amount) {
    point_items_collected+=amount;
    point_items_collected=std::clamp(point_items_collected,0,1000000);
}
std::int32_t PlayerRecord::add_power_and_check_level(std::int32_t amount) {
    if (power>=max_power) return false;
    power+=amount;
    if (power>max_power) {
        power=max_power;
        current_front->report_spell_result(2,0);
    }
    return (power-amount)/power_per_level != power/power_per_level;
}
}
