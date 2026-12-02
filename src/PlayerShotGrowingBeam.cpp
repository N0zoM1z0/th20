#include "PlayerStorage.hpp"
#include "Animation.hpp"
#include "DamageRegion.hpp"
#include "MotionMath.hpp"
namespace th20 {
extern const float native_two;
std::int32_t PlayerShot::update_growing_beam() {
    auto& movement=motion;
    movement.accelerate(0.1f);
    float length=16.0f;
    auto& handle=handle_18;
    auto* animation=handle.find_child(9,0);
    if (animation) {
        animation->set_scale_x(motion.speed()+animation->scale_x_value());
        length=animation->scale_x_value();
    }
    auto* region=damage.resolve();
    if (region) {
        Vector3 position;
        Vector2 dimensions;
        normalize_to_length(position,motion.motion_vector(),-length/native_two);
        position+=motion.position_ref();
        region->set_position(position);
        region->set_angle(static_cast<float>(motion.angle_ref()));
        dimensions={length,28.0f};
        region->set_dimensions(dimensions);
        region->set_damage(field_ac);
    }
    auto& clock=timer_1c;
    if (clock.at_least(130)) return 1;
    return 0;
}
}
