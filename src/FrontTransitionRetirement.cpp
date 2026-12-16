#include "MenuProtocol.hpp"
#include "HudGauge.hpp"
#include "Session.hpp"
#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
extern std::uint8_t* prefetched_front_message;

void FrontInf::retire_for_transition() {
    if (!session.stage_restart_value() && !session.continuing_value()) {
        current_animation_pool->release_file_slot(6);
    } else {
        current_animation_pool->retire_file_animations(6, 0);
    }
    message_file = nullptr;
    if (has_dialogue()) {
        process_allocator->release_object(dialogue);
        dialogue = nullptr;
        dialogue = nullptr;
    }
    if (!session.stage_restart_value() && !session.continuing_value()) {
        TH20_RELEASE_BYTES_AND_RESET(message_bytes);
        message_bytes = nullptr;
        prefetched_front_message = nullptr;
    } else {
        prefetched_front_message = message_bytes;
    }
    if (update_node) update_node->disable();
    {
        result_banner_handles[0].retire();
        result_banner_handles[1].retire();
        boss_profile_marker.retire();
    }
    for (std::int32_t i = 0; i < 10; ++i) {
        boss_icon_handles[i] = 0;
    }
    for (std::int32_t i = 0; i < 10; ++i) {
        bonus_digit_handles[i].retire();
    }
    set_boss_icon_count(0);
    boss_panels[0].handles_spawned = 0;
    boss_panels[1].handles_spawned = 0;
    boss_panels[2].handles_spawned = 0;
    front_flags.bits |= front_flag::transition_retired;
}
}
