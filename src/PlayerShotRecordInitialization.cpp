#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_negative_pi, native_two;
std::int32_t PlayerShot::initialize_vertical_target_spread(std::int32_t) {
    float closest = 999.0f;
    auto& list = context->enemy_controller()->enemy_list();
    {
        auto iterator = list.begin();
        auto* finish = list.end();
        for (; iterator.differs(finish); iterator.advance()) {
            auto* entry = iterator.get();
            if (!entry->node_access()->state_value().flag_00_bit_0() &&
                !entry->node_access()->state_value().flag_00_bit_5() &&
                !entry->node_access()->state_value().flag_04_bit_11() &&
                !entry->node_access()->state_value().flag_04_bit_10() &&
                closest > entry->node_access()->position_ref().y - motion.position_ref().y) {
                closest = entry->node_access()->position_ref().y - motion.position_ref().y;
                auto* record = context->player()->shot_record(record_index);
                auto& movement = motion;
                movement.set_angle(geometry::direction_xy(motion.position_ref(), entry->node_access()->position_ref()) + process_bullet_random.signed_unit() * record->launch_spread);
            }
        }
    }
    return 0;
}
float PlayerShotController::angle_value() const { return static_cast<float>(angle_12560); }
float PlayerShotController::spread_factor() const { return field_12564; }
std::int32_t PlayerShot::initialize_option_pattern_angle(std::int32_t) {
    auto* record = context->player()->shot_record(record_index);
    Vector3 position;
    return field_110->previous_fixed_ref().to_vector3(position),
        motion.set_position(position),
        motion.set_angle(owner->angle_value() + record->angle + record->launch_spread * owner->spread_factor()),
        0;
}
std::int32_t PlayerShot::initialize_local_nearest_target(std::int32_t) {
    auto* controller = context->enemy_controller();
    auto& position = motion.position_ref();
    auto target_handle = controller->nearest_target(position, 128.0f);
    if (target_handle.get()) {
        auto* enemy = target_handle.resolve();
        auto& movement = motion;
        auto& target = enemy->position_ref();
        auto& position = motion.position_ref();
        movement.set_angle(geometry::direction_xy(position, target));
    } else {
        auto& movement = motion;
        movement.set_angle(native_negative_pi / native_two);
    }
    return 0;
}
std::int32_t PlayerShot::initialize_noop(std::int32_t) { return 0; }
} // namespace th20
