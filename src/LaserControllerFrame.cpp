#include "LaserParameters.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "NativeRendererClassificationOwner.hpp"

namespace th20 {

void LaserController::unlink_laser(Laser* chosen) {
    chosen->link.detach();
    --count;
}

std::int32_t LaserController::update() {
    current_animation_pool->select_view(view_index);
    {
        auto& list = active;
        auto it = list.begin();
        auto* last = list.end();
        for (; it.differs(last); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->frame_flags.retirement_phase != 0) {
                ++link->node_access()->frame_flags.retirement_phase;
                if (link->node_access()->frame_flags.retirement_phase >= 2) {
                    link->node_access()->slot_24();
                    unlink_laser(link->node_access());
                    process_allocator->release_referenced_object(link->node_access());
                    continue;
                }
            }
            if (link->node_access()->state == 1) {
                link->node_access()->slot_24();
                unlink_laser(link->node_access());
                process_allocator->release_referenced_object(link->node_access());
                continue;
            }
            if (link->node_access()->frame_flags.collision_only != 0) {
                link->node_access()->check_player_collision(1);
                continue;
            }
            if (link->node_access()->update() != 0) {
                link->node_access()->slot_24();
                unlink_laser(link->node_access());
                process_allocator->release_referenced_object(link->node_access());
                continue;
            }
            link->node_access()->age++;
            link->node_access()->flags |= 1u;
        }
    }
    return 1;
}

std::int32_t LaserController::draw() {
    current_animation_pool->select_view(view_index);
    static_cast<NativeRendererClassificationOwner*>(current_animation_pool)->perform_classification_44f3d0(
        12, view_index);
    {
        auto& list = active;
        auto it = list.begin();
        auto* last = list.end();
        for (; it.differs(last); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->state != 1)
                link->node_access()->draw();
        }
    }
    return 1;
}

} // namespace th20
