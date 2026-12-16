// Cancel every active bullet within a radius of center.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "BulletDistance.hpp"
namespace th20 {
std::int32_t BulletInf::cancel_near(const FVector& center,float radius,std::int32_t mode) {
    std::int32_t cancelled=0;
    {
        auto& list=active;
        auto it=list.begin();
        auto* last=list.end();
        for(;it.differs(last);it.advance()) {
            auto* entry=it.get();
            auto* bullet=entry->node_value();
            if (bullet->state!=bullet_state::spawning && bullet->state!=bullet_state::active) continue;
            if (bullet_distance_within(bullet->position,center,bullet->size.x/2.0f+radius)) {
                bullet->cancel(mode);
                ++cancel_counter;
                ++cancelled;
            }
        }
    }
    return cancelled;
}
}
