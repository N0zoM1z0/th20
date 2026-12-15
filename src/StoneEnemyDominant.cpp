#include "WeaponStoneInfo.hpp"
#include "StoneEnemyRecord.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

namespace th20 {

std::int32_t StoneEnemyCtrlInf::dominant_stone_class() {
    if (stone_active_value() && records.front()) {
        return records.front()->node_value()->stone_class;
    } else {
        std::int32_t maximum = -1;
        std::int32_t selected = 0;
        if (player_record(0)->clamped_red_stone_charge() > maximum) {
            maximum = player_record(0)->clamped_red_stone_charge();
            selected = 0;
        }
        if (player_record(0)->clamped_blue_stone_charge() > maximum) {
            maximum = player_record(0)->clamped_blue_stone_charge();
            selected = 1;
        }
        if (player_record(0)->clamped_yellow_stone_charge() > maximum) {
            maximum = player_record(0)->clamped_yellow_stone_charge();
            selected = 2;
        }
        if (player_record(0)->clamped_green_stone_charge() > maximum) {
            selected = 3;
        }
        return selected;
    }
}

}
