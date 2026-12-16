#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
namespace th20 {
std::int32_t ShotInf::update_homing() {
    if (state==player_shot_state::expiring) return 0;
    if (!context->enemy_controller()) {
        target=0;
        goto accelerate_without_target;
    } else if (!target.get()) {
        auto* controller=context->enemy_controller();
        auto& position=motion.position_ref();
        target=controller->nearest_target(position,256.0f);
    }
    if (target.get()) {
        {
            auto* controller=context->enemy_controller();
            auto identifier=target.get();
            if (!controller->has_identifier(identifier)) {
                target=0;
                goto accelerate_without_target;
            }
        }
        {
            auto* enemy=target.resolve();
            if (enemy->targeting_disabled()) {
                target=0;
                goto accelerate_without_target;
            }
            auto& target=enemy->position_ref();
            auto& position=motion.position_ref();
            float direction=geometry::direction_xy(position,target);
            float difference=angle_difference(direction,static_cast<float>(motion.angle_ref()));
            float speed=motion.speed();
            auto& clock=timer_ref();
            if (clock.less_than(60)) {
                if (scalar_math::absolute(difference)>=constants::pi*constants::one/4.0f) {
                    speed-=0.2f;
                    if (speed<4.0f) speed=4.0f;
                } else if (scalar_math::absolute(difference)<constants::pi/12.0f) {
                    speed+=0.2f;
                    if (speed>16.0f) speed=16.0f;
                }
                { auto& movement=motion; auto& angle=motion.angle_ref();
                  movement.set_angle(static_cast<float>(angle+difference*0.08f)); }
                { auto& movement=motion; movement.set_speed(speed); }
            } else {
                auto& movement=motion; movement.set_speed(speed+0.2f);
            }
        }
    } else {
accelerate_without_target:
        float speed=motion.speed();
        speed+=0.1f;
        if (speed>16.0f) speed=16.0f;
        auto& movement=motion; movement.set_speed(speed);
    }
    return 0;
}
}
