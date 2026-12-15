// Complete native ShotInf lifetime and controller reset chain.
// Independently exact physical originals: 269B reset, 32B timer wrapper,
// 166B ShotInf retire, 55B controller recycle, 41B heap ownership.
// The distinct 67B DamageHandle::resolve is exact in its own source owner.
#include "PlayerStorage.hpp"
#include "DamageRegion.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
void PlayerShotController::set_shot_frame(std::int32_t value) {
    timer_12400 = value;
}
void PlayerShotController::reset_all() {
    // Iterator and its observed callback registrations must be fully
    // retired before any of the three original controller timers reset.
    {
        auto& list = active;
        auto iterator = list.begin();
        auto* end = list.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            link->node_access()->retire();
        }
    }
    set_shot_frame(-1);
    timer_12410 = -1;
    timer_12420 = 0;
    group_shot_counts.fill(0);
}

// Complete original 41B owned-shot bit predicate.
bool ShotInf::heap_owned() const {
    return (identifier & 0x01000000u) ? true : false;
}

// Actual 55B PlayerShotController recycle: return only pool-owned shots.
void PlayerShotController::return_to_free(ShotInf* shot) {
    if (!shot->heap_owned()) {
        auto& list = free;
        list.prepend(&shot->link);
    }
}

// Complete original 166B ShotInf retirement and conditional destruction.
// DamageHandle::resolve is independently whole exact in its own source
// provider and has its own original native 67-byte accounting.
void ShotInf::retire() {
    state = 0;
    { animation.retire(); }
    if (context->hit_controller()) {
        HitInf* region = damage.resolve();
        if (region) { region->retire(); }
    }
    link.detach();
    auto* controller = owner;
    controller->return_to_free(this);
    auto previous = identifier;
    identifier = 0;
    if (previous & 0x01000000u) {
        process_allocator->release_object(this);
    }
}
}
