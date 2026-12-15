#include "FloatConstants.hpp"
#include "Player.hpp"
#include "PlayerShotRecord.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom script_random;
std::int32_t ShotInf::initialize_vertical_target_spread(std::int32_t) {
    float closest = 999.0f;
    auto& list = context->enemy_controller()->enemy_list();
    {
        auto iterator = list.begin();
        auto* finish = list.end();
        for (; iterator.differs(finish); iterator.advance()) {
            auto* entry = iterator.get();
            if (!entry->node_access()->state_value().is_hurtbox_disabled() &&
                !entry->node_access()->state_value().is_intangible() &&
                !entry->node_access()->state_value().is_untargetable() &&
                !entry->node_access()->state_value().is_viewport_relative() &&
                closest > entry->node_access()->position_ref().y - motion.position_ref().y) {
                closest = entry->node_access()->position_ref().y - motion.position_ref().y;
                auto* record = context->player()->shot_record(record_index);
                auto& movement = motion;
                movement.set_angle(geometry::direction_xy(motion.position_ref(), entry->node_access()->position_ref()) + script_random.signed_unit() * record->launch_spread);
            }
        }
    }
    return 0;
}
float PlayerShotController::angle_value() const { return static_cast<float>(fire_angle); }
float PlayerShotController::spread_factor() const { return field_12564; }
std::int32_t ShotInf::initialize_option_pattern_angle(std::int32_t) {
    auto* record = context->player()->shot_record(record_index);
    FVector position;
    return source_option->previous_fixed_ref().to_vector3(position),
        motion.set_position(position),
        motion.set_angle(owner->angle_value() + record->angle + record->launch_spread * owner->spread_factor()),
        0;
}
std::int32_t ShotInf::initialize_local_nearest_target(std::int32_t) {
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
        movement.set_angle(constants::negative_pi / constants::two);
    }
    return 0;
}
std::int32_t ShotInf::initialize_noop(std::int32_t) { return 0; }
} // namespace th20
