// Cancel every active bullet not in state 0 or 3; returns the count.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
namespace th20 {
std::int32_t BulletInf::cancel_all(std::int32_t mode) {
    std::int32_t cancelled=0;
    {
        auto& list=active_list();
        auto it=list.begin();
        auto* last=list.end();
        for(;it.differs(last);it.advance()) {
            auto* entry=it.get();
            auto* bullet=entry->node_value();
            if (bullet->state==bullet_state::inactive || bullet->state==bullet_state::hit) continue;
            bullet->cancel(mode);
            ++cancelled;
        }
    }
    return cancelled;
}
}

namespace th20 {
IntrusiveList<Bullet>& BulletInf::active_list() { return active; }
}
