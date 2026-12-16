#include "GameplayProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "HudGauge.hpp"
#include "Weapon.hpp"

namespace th20 {


void WeaponStoneInf::process_item_drop(std::int32_t amount) {
    if (current_front->has_dialogue()!=0)
        return;
    if (phase!=stone_phase::charging)
        return;

    const std::int32_t interval=player_record(0)->passive_uses_main_stone_value()!=0 ? 15 : 10;
    if (player_record(0)->item_gauge_bonus_enabled_value()!=0 &&
        player_record(0)->clamped_weapon_gauge()%interval==interval-1) {
        ++amount;
        passive_stone->set_passive(1);
    }

    if (player_record(0)->clamped_weapon_gauge()>=player_record(0)->clamped_weapon_gauge_max()) {
        if (phase==stone_phase::charging) {
            player_record(0)->set_weapon_gauge(player_record(0)->clamped_weapon_gauge_max());
            complete_item_progress();
        }
    } else {
        player_record(0)->add_weapon_gauge(amount);
        if (player_record(0)->clamped_weapon_gauge()>=player_record(0)->clamped_weapon_gauge_max()) {
            player_record(0)->set_weapon_gauge(player_record(0)->clamped_weapon_gauge_max());
            complete_item_progress();
        }
    }
}
}
