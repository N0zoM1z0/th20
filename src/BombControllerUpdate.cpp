#include "SystemProtocol.hpp"
#include "Bomb.hpp"
#include "SprtCtrlInf.hpp"
#include "EnemyController.hpp"

namespace th20 {

std::int32_t BombInf::update() {
    current_animation_pool->select_view(view_index);
    if (active_bomb != nullptr) {
        if (active())
            enemy_controller(0)->notify_player_death();
        if (active_bomb->update())
            finish();
    }
    age++;
    return chain_action::continue_chain;
}

} // namespace th20
