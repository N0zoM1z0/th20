#include "Bomb.hpp"
#include "Card.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "BombPulse.hpp"

namespace th20 {

std::int32_t BombBaseInf::start(std::int32_t index) {
    select_context(index);
    age = 0;
    unread_cleared_animation = 0u;
    context->card()->refresh();
    auto* enemies = context->enemy_controller();
    enemies->add_bomb_count(1);
    motion = context->player()->position_ref();
    return 0;
}

} // namespace th20
