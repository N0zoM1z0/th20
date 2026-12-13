#include "Player.hpp"
#include "GameController.hpp"
#include "WeaponStoneInfo.hpp"
#include "EnemyController.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
namespace th20 {
std::int32_t GameController::primary_enemies_empty() {
    return (enemy_controller(0) && enemy_controller(0)->count()) ? 0 : 1;
}
} // namespace th20

using namespace th20;

std::int32_t PlayerInf::shot_enabled() {
    return ((entity_flags.bits >> 2) & 1) == 0 ? 1 : 0;
}

namespace th20 {
void WeaponStoneInfo::update_shot_activity(bool idle) {
    if (idle) {
        weapon_28->activate_main();
        if (player(0)->focused_mode()) weapon_2c->activate_focused();
        else weapon_30->activate_unfocused();
    } else {
        if (player_record(0)->field_10_value() != player_record(0)->field_14_value()) {
            if (!player(0)->focused_mode()) weapon_2c->activate_focused();
            else weapon_30->activate_unfocused();
        }
    }
}
}
