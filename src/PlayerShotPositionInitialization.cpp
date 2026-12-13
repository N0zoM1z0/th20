#include "Player.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom script_random;
extern const float native_pi, native_negative_pi, native_two;
void Motion::add_position_x(float value) { position.x += value; }
} // namespace th20

using namespace th20;

Vector3& PlayerInf::vector_20c4_ref() { return vector_20c4; }

namespace th20 {
std::int32_t PlayerShot::initialize_horizontal_jitter_scale(std::int32_t) {
    auto& movement = motion;
    movement.add_position_x(script_random.signed_unit() * 32.0f);
    auto& animation = handle_18;
    animation.set_scale(native_two, native_two);
    return 0;
}
std::int32_t PlayerShot::initialize_bottom_horizontal_jitter(std::int32_t) {
    auto& movement = motion;
    movement.set_position_y(480.0f);
    auto& jitter_movement = motion;
    jitter_movement.add_position_x(script_random.signed_unit() * 32.0f);
    return 0;
}
std::int32_t PlayerShot::initialize_retained_target(std::int32_t) {
    if (!context->enemy_controller()) {
        handle_a0 = 0;
        goto finished;
    } else if (!handle_a0.get()) {
        auto* controller = context->enemy_controller();
        auto& position = motion.position_ref();
        handle_a0 = controller->nearest_target(position, 640.0f);
    }
    if (handle_a0.get()) {
        {
            auto* controller = context->enemy_controller();
            auto identifier = handle_a0.get();
            if (!controller->has_identifier(identifier)) {
                handle_a0 = 0;
                goto finished;
            }
        }
        {
            auto* enemy = handle_a0.resolve();
            if (enemy->targeting_disabled()) {
                handle_a0 = 0;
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
std::int32_t PlayerShot::initialize_retained_target_spread(std::int32_t) {
    if (!context->enemy_controller()) {
        handle_a0 = 0;
        goto finished;
    } else if (!handle_a0.get()) {
        auto* controller = context->enemy_controller();
        auto& position = motion.position_ref();
        handle_a0 = controller->nearest_target(position, 640.0f);
    }
    if (handle_a0.get()) {
        {
            auto* controller = context->enemy_controller();
            auto identifier = handle_a0.get();
            if (!controller->has_identifier(identifier)) {
                handle_a0 = 0;
                goto finished;
            }
        }
        {
            auto* enemy = handle_a0.resolve();
            if (enemy->targeting_disabled()) {
                handle_a0 = 0;
                goto finished;
            }
            float direction = geometry::direction_xy(motion.position_ref(), enemy->position_ref()) + script_random.signed_unit() * native_pi * 5.0f / 90.0f;
            auto& movement = motion;
            movement.set_angle(direction);
        }
    }
finished:
    return 0;
}
std::int32_t PlayerShot::initialize_flag_114(std::int32_t) {
    byte_114 = 1;
    return 0;
}
std::int32_t PlayerShot::initialize_motion_biased_angle(std::int32_t) {
    byte_114 = 1;
    flags_3c.bits &= ~1u;
    auto& movement = motion;
    movement.set_angle(context->player()->vector_20c4_ref().x < -0.1f
        ? -(native_pi / 180.0f) * 6.0f + native_negative_pi / native_two
        : context->player()->vector_20c4_ref().x > 0.1f
            ? (native_pi / 180.0f) * 6.0f + native_negative_pi / native_two
            : native_negative_pi / native_two);
    return 0;
}
} // namespace th20
