#include "FloatConstants.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "PlayerShotRecord.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
namespace th20 {
std::int32_t PlayerShotController::pattern_frame() const { return pattern_timer; }
std::int32_t ShotInf::initialize_nearest_target(std::int32_t) {
    auto* controller = context->enemy_controller();
    auto& position = motion.position_ref();
    target = controller->nearest_target(position, 400.0f);
    if (target.get()) {
        auto* enemy = target.resolve();
        auto& movement = motion;
        auto& target = enemy->position_ref();
        auto& position = motion.position_ref();
        movement.set_angle(geometry::direction_xy(position, target));
    } else {
        auto& movement = motion;
        movement.set_angle(constants::negative_pi / constants::two);
    }
    return 0;
}
std::int32_t ShotInf::initialize_wave_angle(std::int32_t) {
    auto* record = context->player()->shot_record(record_index);
    Angle angle;
    angle = (constants::pi * constants::two / 120.0f) * (player(0)->shot_controller()->pattern_frame() % 120);
    angle = record->wave_amplitude * scalar_math::sine(static_cast<float>(angle));
    if (record->angle < constants::negative_pi / constants::two - 0.001f) {
        angle *= -1.0f;
    } else if (record->angle < constants::negative_pi / constants::two + 0.001f) {
        return 0;
    }
    angle += record->angle;
    auto& movement = motion;
    movement.set_angle(static_cast<float>(angle));
    return 0;
}
}