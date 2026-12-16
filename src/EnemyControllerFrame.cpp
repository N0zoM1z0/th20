#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "EnemyController.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "HudGauge.hpp"
#include "Player.hpp"
#include "WeaponStoneInfo.hpp"

using namespace th20;

void PlayerInf::set_clock_accelerated(std::uint32_t value) {
    entity_flags.clock_accelerated_view.clock_accelerated = value;
}

namespace th20 {

std::int32_t Timer::operator/(std::int32_t divisor) const {
    return current / divisor;
}

} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::update() {
    current_animation_pool->select_view(player_index);
    // Original frame-local tally of visited enemies; the release build does not consume it.
    std::int32_t processed_enemies = 0;
    data.frame_secondary_damage = 0;
    data.frame_damage = 0;
    if (countdown_active > 0) {
        if (countdown_timer.greater_than(0)) {
            countdown_timer--;
            if (countdown_timer.at_most(0)) {
                countdown_active = 0;
                countdown_timer = 0;
            }
        }
        current_front->set_phase_time(countdown_timer / 60, (countdown_timer % 60) * 100 / 60);
    }
    {
        auto& list = enemies;
        for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
            auto* link = it.get();
            if (((link->node_access()->state.flags.state_word >> enemy_state_flag::marked_for_release_bit) & 1u) || link->node_access()->tick()) {
                process_allocator->release_referenced_object(link->node_access());
            } else {
                link->node_access()->state.flags.state_word &= ~enemy_state_flag::ticked_this_frame;
            }
            ++processed_enemies;
        }
    }
    { stone_enemy_controller()->update(); }
    if (context->player()->clock_scale_value() > 1.01f) {
        context->player()->set_clock_accelerated(1);
    } else {
        context->player()->set_clock_accelerated(0);
    }
    context->player()->set_clock_scale(1.0f);
    data.unread_update_clock++;
    return chain_action::continue_chain;
}
