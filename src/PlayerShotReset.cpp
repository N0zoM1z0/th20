// ShotInf lifetime and PlayerShotController reset.
#include "GameplayProtocol.hpp"
#include "PlayerStorage.hpp"
#include "DamageRegion.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
void PlayerShotController::set_shot_frame(std::int32_t value) {
    main_shot_timer = value;
}
void PlayerShotController::reset_all() {
    // Retire every active shot before the three controller timers reset.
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
    secondary_shot_timer = -1;
    startup_timer = 0;
    group_shot_counts.fill(0);
}

// True when the shot was heap-allocated rather than taken from the pool.
bool ShotInf::heap_owned() const {
    return (identifier & 0x01000000u) ? true : false;
}

// Returns pool-owned shots to the free list; heap shots are left alone.
void PlayerShotController::return_to_free(ShotInf* shot) {
    if (!shot->heap_owned()) {
        auto& list = free;
        list.prepend(&shot->link);
    }
}

// Retires a shot and conditionally destroys it.
void ShotInf::retire() {
    state = player_shot_state::inactive;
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
