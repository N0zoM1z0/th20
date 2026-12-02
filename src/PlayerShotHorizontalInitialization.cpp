#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"
namespace th20 {
namespace scalar_math {
float absolute_forward(float value) { return absolute(value); }
}
bool EnemyState::flag_00_bit_0() { return flags.word_00 & 1u; }
bool EnemyState::flag_00_bit_5() { return (flags.word_00 >> 5) & 1u; }
bool EnemyState::flag_04_bit_11() { return (flags.word_04 >> 11) & 1u; }
bool EnemyState::flag_04_bit_10() { return (flags.word_04 >> 10) & 1u; }
std::int32_t PlayerShot::initialize_horizontal_target(std::int32_t) {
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
std::int32_t PlayerShot::initialize_targeted_sweep(std::int32_t) {
    handle_a0 = 0;
    flags_3c.shot_target_view.mode = 0;
    return 0;
}
} // namespace th20
