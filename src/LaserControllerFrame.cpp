#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "LaserParameters.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {

void LaserInf::unlink_laser(LaserDataInf* chosen) {
    chosen->link.detach();
    --count;
}

std::int32_t LaserInf::update() {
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
                    link->node_access()->release_resources();
                    unlink_laser(link->node_access());
                    process_allocator->release_referenced_object(link->node_access());
                    continue;
                }
            }
            if (link->node_access()->state == laser_state::erasing) {
                link->node_access()->release_resources();
                unlink_laser(link->node_access());
                process_allocator->release_referenced_object(link->node_access());
                continue;
            }
            if (link->node_access()->frame_flags.collision_only != 0) {
                link->node_access()->check_player_collision(1);
                continue;
            }
            if (link->node_access()->update() != 0) {
                link->node_access()->release_resources();
                unlink_laser(link->node_access());
                process_allocator->release_referenced_object(link->node_access());
                continue;
            }
            link->node_access()->age++;
            link->node_access()->flags |= laser_flag::updated;
        }
    }
    return chain_action::continue_chain;
}

std::int32_t LaserInf::draw() {
    current_animation_pool->select_view(view_index);
    current_animation_pool->select_draw_layer(
        12, view_index);
    {
        auto& list = active;
        auto it = list.begin();
        auto* last = list.end();
        for (; it.differs(last); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->state != laser_state::erasing)
                link->node_access()->draw();
        }
    }
    return chain_action::continue_chain;
}

} // namespace th20
