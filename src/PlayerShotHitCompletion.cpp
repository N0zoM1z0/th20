#include "PlayerStorage.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t PlayerShot::finish_hit() {
    if (byte_114==0) {
        auto* animation=handle_18.resolve();
        motion.position_ref().z=0.1f;
        animation->interrupt_mode1();
        field_9c=2;
        auto& movement=motion; movement.set_speed(motion.speed()/8.0f);
        animation->vector_5bc=motion.position_ref();
        damage.retire();
        damage=0;
    }
    return field_ac;
}
}
