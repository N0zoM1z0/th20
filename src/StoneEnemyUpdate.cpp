#include "WeaponStoneInfo.hpp"
#include "StoneEnemyRecord.hpp"
#include "Session.hpp"
#include "EnemyController.hpp"
#include "GameRandom.hpp"
#include "HudGauge.hpp"

#include <algorithm>

namespace th20 {
extern void* native_scene_task_5c6114;
extern GameRandom script_random;

namespace {
// Health by stone color and attack level.
const std::int32_t stone_health[4][5] = {
    {3200, 3400, 3700, 3900, 4000},
    {3200, 3400, 3700, 3900, 4000},
    {3200, 3400, 3700, 3900, 4000},
    {3200, 3400, 3700, 3900, 4000},
};
const char* stone_script[4] = {"StoneR", "StoneB", "StoneY", "StoneG"};
}

std::int32_t PlayerRecord::forced_stone_class() { return field_98 = std::clamp(field_98, -1, 4); }
void PlayerRecord::set_forced_stone_class(std::int32_t value) {
    field_98 = value;
    field_98 = std::clamp(field_98, -1, 4);
}
std::int32_t PlayerRecord::clamped_field_64() { return field_64 = std::clamp(field_64, 0, 1000); }
std::int32_t PlayerRecord::clamped_field_68() { return field_68 = std::clamp(field_68, 0, 1000); }
std::int32_t PlayerRecord::clamped_field_6c() { return field_6c = std::clamp(field_6c, 0, 1000); }
std::int32_t PlayerRecord::clamped_field_70() { return field_70 = std::clamp(field_70, 0, 1000); }
std::int32_t PlayerRecord::stone_level_red() { return field_74 = std::clamp(field_74, 0, 4); }
std::int32_t PlayerRecord::stone_level_blue() { return field_78 = std::clamp(field_78, 0, 4); }
std::int32_t PlayerRecord::stone_level_yellow() { return field_7c = std::clamp(field_7c, 0, 4); }
std::int32_t PlayerRecord::stone_level_green() { return field_80 = std::clamp(field_80, 0, 4); }
void PlayerRecord::spend_stone_charge(std::int32_t amount) {
    field_5c -= amount;
    field_5c = std::clamp(field_5c, 0, 10000);
}

void StoneEnemyController::update() {
    if (session.field_70_is_two()) player_record(0)->set_field_5c(0);
    if (enemy_controller(0) && enemy_controller(0)->graze_reward_active() &&
        byte_b0_value() == 0 && current_front->has_dialogue() == 0) {
        if (timer_28 % 3 <= 1) player_record(0)->add_field_5c(1);
        timer_28++;
    }
    if (byte_b0_value() == 0) {
        if (player_record(0)->clamped_field_5c() >= player_record(0)->clamped_field_60() &&
            current_front->has_dialogue() == 0 && !native_scene_task_5c6114) {
            EnemySpawn spawn;
            std::int32_t color = 0, charge = -1, level = 0;
            if (player_record(0)->forced_stone_class() >= 0) {
                color = player_record(0)->forced_stone_class();
                switch (color) {
                case 0:
                default:
                    level = player_record(0)->stone_level_red();
                    break;
                case 1:
                    level = player_record(0)->stone_level_blue();
                    break;
                case 2:
                    level = player_record(0)->stone_level_yellow();
                    break;
                case 3:
                    level = player_record(0)->stone_level_green();
                }
                player_record(0)->set_forced_stone_class(-1);
            } else {
                if (player_record(0)->clamped_field_64() > charge) {
                    charge = player_record(0)->clamped_field_64();
                    level = player_record(0)->stone_level_red();
                    color = 0;
                }
                if (player_record(0)->clamped_field_68() > charge) {
                    charge = player_record(0)->clamped_field_68();
                    level = player_record(0)->stone_level_blue();
                    color = 1;
                }
                if (player_record(0)->clamped_field_6c() > charge) {
                    charge = player_record(0)->clamped_field_6c();
                    level = player_record(0)->stone_level_yellow();
                    color = 2;
                }
                if (player_record(0)->clamped_field_70() > charge) {
                    charge = player_record(0)->clamped_field_70();
                    level = player_record(0)->stone_level_green();
                    color = 3;
                }
            }
            spawn.position = Vector3{script_random.signed_unit() * 144.0f, 120.0f, 0.0f};
            spawn.health = stone_health[color][level];
            byte_b0 = 1;
            enemy_controller(0)->create(stone_script[color], spawn, nullptr);
            switch (color) {
            case 0: player_record(0)->set_field_64(0); break;
            case 1: player_record(0)->set_field_68(0); break;
            case 2: player_record(0)->set_field_6c(0); break;
            case 3: player_record(0)->set_field_70(0);
            }
            player_record(0)->spend_stone_charge(player_record(0)->clamped_field_60() / 3);
            timer_18 = 0;
            scalar_38.begin(60, 4, 1.0f, 0.0f);
            scalar_64.begin(120, 4, 255, 0);
            scalar_84.begin(1320, 5, 1.0f, 0.0f);
        }
    }

    std::int32_t count = 0;
    {
        auto& list = records;
        auto iterator = list.begin();
        auto* finish = list.end();
        for (; iterator.differs(finish); iterator.advance()) {
            auto* link = iterator.get();
            ++count;
            if (link->node_value()->update()) {
                link->node_value()->retire();
                byte_b0 = 0;
            }
        }
    }
    if (byte_b0_value()) {
        if (timer_18.greater_than(10) && count == 0) byte_b0 = 0;
        player_record(0)->set_field_5c(static_cast<std::int32_t>(player_record(0)->clamped_field_60() * scalar_84.evaluate()));
        timer_18++;
        scalar_38.sample();
        scalar_64.sample();
        scalar_84.sample();
        if (!scalar_84.pending() || timer_18.at_least(1800)) {
            {
                byte_b0 = 0;
                timer_18 = 0;
            }
            auto& list = records;
            auto iterator = list.begin();
            auto* finish = list.end();
            for (; iterator.differs(finish); iterator.advance()) {
                auto* link = iterator.get();
                link->node_value()->retire();
            }
        }
    }
}
} // namespace th20
