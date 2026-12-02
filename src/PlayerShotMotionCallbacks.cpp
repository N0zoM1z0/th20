#include "PlayerStorage.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern const float native_negative_pi, native_two;
std::int32_t PlayerShot::update_boundary_reflection() {
    if (field_9c!=1) return 0;
    {
        if (motion.position_x()<-192.0f || motion.position_x()>192.0f) {
            auto& movement=motion;
            movement.set_angle(native_negative_pi/native_two*native_two-static_cast<float>(motion.angle_ref()));
        }
    }
    return 0;
}
std::int32_t PlayerShot::update_accelerating() {
    if (field_9c==1) {
        auto& movement=motion; movement.accelerate(0.1f);
    }
    return 0;
}
std::int32_t PlayerShot::update_short_decelerating() {
    if (field_9c==1) {
        auto& movement=motion; movement.accelerate(-0.22f);
    }
    auto& clock=timer_ref();
    if (clock.at_least(20)) return -1;
    return 0;
}
std::int32_t PlayerShot::update_downward_steering() {
    if (field_9c==1) {
        auto& movement=motion; movement.accelerate(0.1f);
        motion.advance_angle((native_negative_pi/native_two-static_cast<float>(motion.angle_ref()))*0.05f);
    }
    return 0;
}
extern GameRandom process_bullet_random;
extern const float native_pi, native_zero;
std::int32_t PlayerShot::update_delayed_acceleration() {
    if (field_9c!=1) return 0;
    {
        auto& clock=timer_ref();
        if (clock.less_than(120)) {
            if (motion.speed()>0.0f) {
                { auto& movement=motion; movement.accelerate(-0.95f); }
                if (motion.speed()<=0.2f) {
                    auto& movement=motion; movement.set_speed(0.2f);
                }
            }
        } else {
            auto& movement=motion; movement.accelerate(0.2f);
        }
    }
    return 0;
}
std::int32_t PlayerShot::update_wandering() {
    if (timer_1c%30==0) {
        parameters_b8.values[0]=process_bullet_random.signed_unit()*(native_pi/180.0f);
        parameters_b8.values[1]=process_bullet_random.signed_unit()*0.2f;
    }
    { auto& movement=motion; movement.advance_angle(parameters_b8.values[0]); }
    if (motion.speed()>=native_two || parameters_b8.values[1]>=native_zero) {
        auto& movement=motion; movement.accelerate(parameters_b8.values[1]);
    }
    return 0;
}
std::int32_t PlayerShot::initialize_wandering(std::int32_t) {
    byte_114=1;
    auto& movement=motion;
    movement.set_angle(process_bullet_random.signed_unit()*(native_pi/18.0f)+native_negative_pi/native_two);
    parameters_b8.values[0]=0.0f;
    parameters_b8.values[1]=0.0f;
    return 0;
}
}
