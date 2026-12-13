#include "HudGauge.hpp"
#include "Session.hpp"
#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"
#include "NativeFileClearPoolView.hpp"

namespace th20 {
extern std::uint8_t* prefetched_front_message;

void FrontInf::retire_for_transition() {
    if (!session.flag0_value() && !session.flag4_value()) {
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(6);
    } else {
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(6, 0);
    }
    message_file = nullptr;
    if (has_dialogue()) {
        process_allocator->release_object(dialogue);
        dialogue = nullptr;
        dialogue = nullptr;
    }
    if (!session.flag0_value() && !session.flag4_value()) {
        TH20_RELEASE_BYTES_AND_RESET(message_bytes);
        message_bytes = nullptr;
        prefetched_front_message = nullptr;
    } else {
        prefetched_front_message = message_bytes;
    }
    if (update_node) update_node->disable();
    {
        handles_bc[0].retire();
        handles_bc[1].retire();
        handle_cc.retire();
    }
    for (std::int32_t i = 0; i < 10; ++i) {
        handles_d0[i] = 0;
    }
    for (std::int32_t i = 0; i < 10; ++i) {
        handles_94[i].retire();
    }
    set_field_180(0);
    boss_panels[0].field_4c = 0;
    boss_panels[1].field_4c = 0;
    boss_panels[2].field_4c = 0;
    front_flags.bits |= 0xe0u;
}
}
