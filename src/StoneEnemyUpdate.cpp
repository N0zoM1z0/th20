#include "GameplayProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "StoneEnemyRecord.hpp"
#include "Session.hpp"
#include "EnemyController.hpp"
#include "GameRandom.hpp"
#include "HudGauge.hpp"

#include <algorithm>

namespace th20 {
extern void* current_stage_clear;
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

std::int32_t PlayerRecord::forced_stone_class() { return pending_stone_color = std::clamp(pending_stone_color, -1, 4); }
void PlayerRecord::set_forced_stone_class(std::int32_t value) {
    pending_stone_color = value;
    pending_stone_color = std::clamp(pending_stone_color, -1, 4);
}
std::int32_t PlayerRecord::clamped_red_stone_charge() { return red_stone_charge = std::clamp(red_stone_charge, 0, 1000); }
std::int32_t PlayerRecord::clamped_blue_stone_charge() { return blue_stone_charge = std::clamp(blue_stone_charge, 0, 1000); }
std::int32_t PlayerRecord::clamped_yellow_stone_charge() { return yellow_stone_charge = std::clamp(yellow_stone_charge, 0, 1000); }
std::int32_t PlayerRecord::clamped_green_stone_charge() { return green_stone_charge = std::clamp(green_stone_charge, 0, 1000); }
std::int32_t PlayerRecord::stone_level_red() { return red_stone_level = std::clamp(red_stone_level, 0, 4); }
std::int32_t PlayerRecord::stone_level_blue() { return blue_stone_level = std::clamp(blue_stone_level, 0, 4); }
std::int32_t PlayerRecord::stone_level_yellow() { return yellow_stone_level = std::clamp(yellow_stone_level, 0, 4); }
std::int32_t PlayerRecord::stone_level_green() { return green_stone_level = std::clamp(green_stone_level, 0, 4); }
void PlayerRecord::spend_stone_charge(std::int32_t amount) {
    stone_gauge -= amount;
    stone_gauge = std::clamp(stone_gauge, 0, 10000);
}

void StoneEnemyCtrlInf::update() {
    if (session.is_spell_practice()) player_record(0)->set_stone_gauge(0);
    if (enemy_controller(0) && enemy_controller(0)->graze_reward_active() &&
        stone_active_value() == 0 && current_front->has_dialogue() == 0) {
        if (gauge_fill_timer % 3 <= 1) player_record(0)->add_stone_gauge(1);
        gauge_fill_timer++;
    }
    if (stone_active_value() == 0) {
        if (player_record(0)->clamped_stone_gauge() >= player_record(0)->clamped_stone_gauge_threshold() &&
            current_front->has_dialogue() == 0 && !current_stage_clear) {
            EnemySpawn spawn;
            std::int32_t color = stone_color::red, charge = -1, level = 0;
            if (player_record(0)->forced_stone_class() >= 0) {
                color = player_record(0)->forced_stone_class();
                switch (color) {
                case stone_color::red:
                default:
                    level = player_record(0)->stone_level_red();
                    break;
                case stone_color::blue:
                    level = player_record(0)->stone_level_blue();
                    break;
                case stone_color::yellow:
                    level = player_record(0)->stone_level_yellow();
                    break;
                case stone_color::green:
                    level = player_record(0)->stone_level_green();
                }
                player_record(0)->set_forced_stone_class(-1);
            } else {
                if (player_record(0)->clamped_red_stone_charge() > charge) {
                    charge = player_record(0)->clamped_red_stone_charge();
                    level = player_record(0)->stone_level_red();
                    color = stone_color::red;
                }
                if (player_record(0)->clamped_blue_stone_charge() > charge) {
                    charge = player_record(0)->clamped_blue_stone_charge();
                    level = player_record(0)->stone_level_blue();
                    color = stone_color::blue;
                }
                if (player_record(0)->clamped_yellow_stone_charge() > charge) {
                    charge = player_record(0)->clamped_yellow_stone_charge();
                    level = player_record(0)->stone_level_yellow();
                    color = stone_color::yellow;
                }
                if (player_record(0)->clamped_green_stone_charge() > charge) {
                    charge = player_record(0)->clamped_green_stone_charge();
                    level = player_record(0)->stone_level_green();
                    color = stone_color::green;
                }
            }
            spawn.position = FVector{script_random.signed_unit() * 144.0f, 120.0f, 0.0f};
            spawn.health = stone_health[color][level];
            stone_active = 1;
            enemy_controller(0)->create(stone_script[color], spawn, nullptr);
            switch (color) {
            case stone_color::red: player_record(0)->set_red_stone_charge(0); break;
            case stone_color::blue: player_record(0)->set_blue_stone_charge(0); break;
            case stone_color::yellow: player_record(0)->set_yellow_stone_charge(0); break;
            case stone_color::green: player_record(0)->set_green_stone_charge(0);
            }
            player_record(0)->spend_stone_charge(player_record(0)->clamped_stone_gauge_threshold() / 3);
            appearance_timer = 0;
            announcement_scale.begin(60, 4, 1.0f, 0.0f);
            announcement_alpha.begin(120, 4, 255, 0);
            gauge_drain.begin(1320, 5, 1.0f, 0.0f);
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
                stone_active = 0;
            }
        }
    }
    if (stone_active_value()) {
        if (appearance_timer.greater_than(10) && count == 0) stone_active = 0;
        player_record(0)->set_stone_gauge(static_cast<std::int32_t>(player_record(0)->clamped_stone_gauge_threshold() * gauge_drain.evaluate()));
        appearance_timer++;
        announcement_scale.sample();
        announcement_alpha.sample();
        gauge_drain.sample();
        if (!gauge_drain.pending() || appearance_timer.at_least(1800)) {
            {
                stone_active = 0;
                appearance_timer = 0;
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
