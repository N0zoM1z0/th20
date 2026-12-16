#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom script_random;
void Motion::add_position_x(float value) { position.x += value; }
} // namespace th20

using namespace th20;

FVector& PlayerInf::frame_velocity_ref() { return frame_velocity; }

namespace th20 {
std::int32_t ShotInf::initialize_horizontal_jitter_scale(std::int32_t) {
    auto& movement = motion;
    movement.add_position_x(script_random.signed_unit() * 32.0f);
    auto& animation = this->animation;
    animation.set_scale(constants::two, constants::two);
    return 0;
}
std::int32_t ShotInf::initialize_bottom_horizontal_jitter(std::int32_t) {
    auto& movement = motion;
    movement.set_position_y(480.0f);
    auto& jitter_movement = motion;
    jitter_movement.add_position_x(script_random.signed_unit() * 32.0f);
    return 0;
}
std::int32_t ShotInf::initialize_retained_target(std::int32_t) {
    if (!context->enemy_controller()) {
        target = 0;
        goto finished;
    } else if (!target.get()) {
        auto* controller = context->enemy_controller();
        auto& position = motion.position_ref();
        target = controller->nearest_target(position, 640.0f);
    }
    if (target.get()) {
        {
            auto* controller = context->enemy_controller();
            auto identifier = target.get();
            if (!controller->has_identifier(identifier)) {
                target = 0;
                goto finished;
            }
        }
        {
            auto* enemy = target.resolve();
            if (enemy->targeting_disabled()) {
                target = 0;
                goto finished;
            }
            auto& movement = motion;
            auto& target = enemy->position_ref();
            auto& position = motion.position_ref();
            movement.set_angle(geometry::direction_xy(position, target));
        }
    }
finished:
    return 0;
}
std::int32_t ShotInf::initialize_retained_target_spread(std::int32_t) {
    if (!context->enemy_controller()) {
        target = 0;
        goto finished;
    } else if (!target.get()) {
        auto* controller = context->enemy_controller();
        auto& position = motion.position_ref();
        target = controller->nearest_target(position, 640.0f);
    }
    if (target.get()) {
        {
            auto* controller = context->enemy_controller();
            auto identifier = target.get();
            if (!controller->has_identifier(identifier)) {
                target = 0;
                goto finished;
            }
        }
        {
            auto* enemy = target.resolve();
            if (enemy->targeting_disabled()) {
                target = 0;
                goto finished;
            }
            float direction = geometry::direction_xy(motion.position_ref(), enemy->position_ref()) + script_random.signed_unit() * constants::pi * 5.0f / 90.0f;
            auto& movement = motion;
            movement.set_angle(direction);
        }
    }
finished:
    return 0;
}
std::int32_t ShotInf::initialize_piercing(std::int32_t) {
    piercing = 1;
    return 0;
}
std::int32_t ShotInf::initialize_motion_biased_angle(std::int32_t) {
    piercing = 1;
    flags.bits &= ~player_shot_flag::syncs_damage_region;
    auto& movement = motion;
    movement.set_angle(context->player()->frame_velocity_ref().x < -0.1f
        ? -(constants::pi / 180.0f) * 6.0f + constants::negative_pi / constants::two
        : context->player()->frame_velocity_ref().x > 0.1f
            ? (constants::pi / 180.0f) * 6.0f + constants::negative_pi / constants::two
            : constants::negative_pi / constants::two);
    return 0;
}
} // namespace th20
