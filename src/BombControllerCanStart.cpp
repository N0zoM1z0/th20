#include "Bomb.hpp"
#include "PlayerRecord.hpp"
#include "EnemyController.hpp"
#include "HudGauge.hpp"

namespace th20 {

bool BombController::can_start() {
    return context->player_record()->clamped_field_cc() > 0 &&
           !active() && current_front && !current_front->has_dialogue() &&
           context->enemy_controller() && context->enemy_controller()->count();
}

} // namespace th20
