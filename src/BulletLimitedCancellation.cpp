// Cancel bullets within a radius, up to limit bullets, setting each one's
// cancellation effect mode.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "BulletDistance.hpp"
namespace th20 {
std::int32_t BulletInf::cancel_near_limited(const FVector& center, float radius,
    std::int32_t mode, std::int32_t limit, std::uint32_t effects) {
    std::int32_t cancelled=0;
    {
        auto& list=active_list();
        auto it=list.begin();
        auto* last=list.end();
        for(;it.differs(last);it.advance()) {
            auto* entry=it.get();
            auto* bullet=entry->node_value();
            if (bullet->state!=bullet_state::spawning && bullet->state!=bullet_state::active) continue;
            if (bullet->collision_cooldown!=0) continue;
            if (bullet_distance_within(bullet->position,center,bullet->size.x/2.0f+radius)) {
                bullet->flags.fields.effect_mode = effects;
                bullet->cancel(mode);
                --limit;
                ++cancel_counter;
                ++cancelled;
                if (limit <= 0) return cancelled;
            }
        }
    }
    return cancelled;
}
}
