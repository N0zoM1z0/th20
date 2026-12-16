// Cancel active bullets within a radius that also pass a predicate. The
// std::function predicate (40 bytes) is passed by value.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "BulletDistance.hpp"
#include <functional>
namespace th20 {
std::int32_t BulletInf::cancel_near_if(const FVector& center,float radius,
    std::function<std::int32_t(FVector&)> predicate) {
    std::int32_t count=0;
    {
        auto& list=active_list();
        auto it=list.begin();
        auto* last=list.end();
        for (;it.differs(last);it.advance()) {
            auto* entry=it.get();
            auto* bullet=entry->node_value();
            if (bullet->state!=bullet_state::spawning && bullet->state!=bullet_state::active) continue;
            if (bullet->collision_cooldown!=0) continue;
            if (bullet_distance_within(bullet->position,center,bullet->size.x/2.0f+radius) &&
                predicate(bullet->position)) {
                bullet->flags.bits &= ~bullet_flag::effect_mode;
                bullet->cancel(0);
                ++cancel_counter;
                ++count;
            }
        }
    }
    return count;
}
}
