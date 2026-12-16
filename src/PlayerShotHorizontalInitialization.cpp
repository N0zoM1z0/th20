#include "GameplayProtocol.hpp"
#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"
namespace th20 {
namespace scalar_math {
float absolute_forward(float value) { return absolute(value); }
}
bool EnemyState::is_hurtbox_disabled() { return flags.script_word & enemy_script_flag::hurtbox_disabled; }
bool EnemyState::is_intangible() { return (flags.script_word >> enemy_script_flag::intangible_bit) & 1u; }
bool EnemyState::is_untargetable() { return (flags.state_word >> enemy_state_flag::untargetable_bit) & 1u; }
bool EnemyState::is_viewport_relative() { return (flags.state_word >> enemy_state_flag::viewport_relative_bit) & 1u; }
std::int32_t ShotInf::initialize_horizontal_target(std::int32_t) {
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
                entry->node_access()->position_ref().y >= motion.position_ref().y - 24.0f &&
                closest > scalar_math::absolute_forward(entry->node_access()->position_ref().x - motion.position_ref().x)) {
                closest = scalar_math::absolute_forward(entry->node_access()->position_ref().x - motion.position_ref().x);
                auto& movement = motion;
                auto& target = entry->node_access()->position_ref();
                auto& position = motion.position_ref();
                movement.set_angle(geometry::direction_xy(position, target));
            }
        }
    }
    return 0;
}
std::int32_t ShotInf::initialize_targeted_sweep(std::int32_t) {
    target = 0;
    flags.shot_target_view.mode = shot_sweep_mode::seeking;
    return 0;
}
} // namespace th20
