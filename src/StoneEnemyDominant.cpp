#include "WeaponStoneInfo.hpp"
#include "StoneEnemyRecord.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

namespace th20 {

std::int32_t StoneEnemyController::dominant_stone_class() {
    if (byte_b0_value() && records.front()) {
        return records.front()->node_value()->field_2c;
    } else {
        std::int32_t maximum = -1;
        std::int32_t selected = 0;
        if (player_record(0)->clamped_field_64() > maximum) {
            maximum = player_record(0)->clamped_field_64();
            selected = 0;
        }
        if (player_record(0)->clamped_field_68() > maximum) {
            maximum = player_record(0)->clamped_field_68();
            selected = 1;
        }
        if (player_record(0)->clamped_field_6c() > maximum) {
            maximum = player_record(0)->clamped_field_6c();
            selected = 2;
        }
        if (player_record(0)->clamped_field_70() > maximum) {
            selected = 3;
        }
        return selected;
    }
}

}
