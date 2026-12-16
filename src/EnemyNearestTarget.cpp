#include "GameplayProtocol.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
using namespace th20;

EnemyHandle EnemyCtrlInf::nearest_target(const FVector& position,float radius) {
    EnemyInf* nearest=nullptr;
    radius*=radius;
    {
        auto& list=enemies;
        auto iterator=list.begin();
        auto* finish=list.end();
        for (;iterator.differs(finish);iterator.advance()) {
            auto* entry=iterator.get();
            auto* enemy=entry->node_value();
            if (!(enemy->state.flags.script_word&enemy_script_flag::hurtbox_disabled) &&
                !((enemy->state.flags.script_word>>enemy_script_flag::intangible_bit)&1u) &&
                !((enemy->state.flags.state_word>>enemy_state_flag::untargetable_bit)&1u) &&
                !((enemy->state.flags.state_word>>enemy_state_flag::viewport_relative_bit)&1u)) {
                float distance=geometry::squared_distance_xy(position,enemy->position_ref());
                if (distance<radius) {
                    radius=distance;
                    nearest=enemy;
                }
            }
        }
    }
    EnemyHandle result;
    if (nearest) result=nearest->identifier_value();
    else result=0;
    return result;
}
