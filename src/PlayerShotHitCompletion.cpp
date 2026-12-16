#include "GameplayProtocol.hpp"
#include "PlayerStorage.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t ShotInf::finish_hit() {
    if (piercing==0) {
        auto* animation=this->animation.resolve();
        motion.position_ref().z=0.1f;
        animation->interrupt_label1();
        state=player_shot_state::expiring;
        auto& movement=motion; movement.set_speed(motion.speed()/8.0f);
        animation->entity_position=motion.position_ref();
        damage.retire();
        damage=0;
    }
    return damage_amount;
}
}
