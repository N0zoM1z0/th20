#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "PlayerStorage.hpp"
#include "GameRandom.hpp"
namespace th20 {
std::int32_t ShotInf::update_boundary_reflection() {
    if (state!=player_shot_state::active) return 0;
    {
        if (motion.position_x()<-192.0f || motion.position_x()>192.0f) {
            auto& movement=motion;
            movement.set_angle(constants::negative_pi/constants::two*constants::two-static_cast<float>(motion.angle_ref()));
        }
    }
    return 0;
}
std::int32_t ShotInf::update_accelerating() {
    if (state==player_shot_state::active) {
        auto& movement=motion; movement.accelerate(0.1f);
    }
    return 0;
}
std::int32_t ShotInf::update_short_decelerating() {
    if (state==player_shot_state::active) {
        auto& movement=motion; movement.accelerate(-0.22f);
    }
    auto& clock=timer_ref();
    if (clock.at_least(20)) return -1;
    return 0;
}
std::int32_t ShotInf::update_downward_steering() {
    if (state==player_shot_state::active) {
        auto& movement=motion; movement.accelerate(0.1f);
        motion.advance_angle((constants::negative_pi/constants::two-static_cast<float>(motion.angle_ref()))*0.05f);
    }
    return 0;
}
extern GameRandom script_random;
std::int32_t ShotInf::update_delayed_acceleration() {
    if (state!=player_shot_state::active) return 0;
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
std::int32_t ShotInf::update_wandering() {
    if (age%30==0) {
        motion_parameters.values[0]=script_random.signed_unit()*(constants::pi/180.0f);
        motion_parameters.values[1]=script_random.signed_unit()*0.2f;
    }
    { auto& movement=motion; movement.advance_angle(motion_parameters.values[0]); }
    if (motion.speed()>=constants::two || motion_parameters.values[1]>=constants::zero) {
        auto& movement=motion; movement.accelerate(motion_parameters.values[1]);
    }
    return 0;
}
std::int32_t ShotInf::initialize_wandering(std::int32_t) {
    piercing=1;
    auto& movement=motion;
    movement.set_angle(script_random.signed_unit()*(constants::pi/18.0f)+constants::negative_pi/constants::two);
    motion_parameters.values[0]=0.0f;
    motion_parameters.values[1]=0.0f;
    return 0;
}
}
