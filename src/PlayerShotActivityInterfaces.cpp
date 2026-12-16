#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "GameController.hpp"
#include "WeaponStoneInfo.hpp"
#include "EnemyController.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
namespace th20 {
std::int32_t GameInf::primary_enemies_empty() {
    return (enemy_controller(0) && enemy_controller(0)->count()) ? 0 : 1;
}
} // namespace th20

using namespace th20;

std::int32_t PlayerInf::shot_enabled() {
    return ((entity_flags.bits >> player_flag::bomb_used_bit) & 1) == 0 ? 1 : 0;
}

namespace th20 {
void WeaponStoneInf::update_shot_activity(bool idle) {
    if (idle) {
        main_stone->activate_main();
        if (player(0)->focused_mode()) focused_stone->activate_focused();
        else unfocused_stone->activate_unfocused();
    } else {
        if (player_record(0)->focused_stone_value() != player_record(0)->unfocused_stone_value()) {
            if (!player(0)->focused_mode()) focused_stone->activate_focused();
            else unfocused_stone->activate_unfocused();
        }
    }
}
}
