#include "HudGauge.hpp"
#include "Session.hpp"
#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
void FrontInf::release_stage_resources() {
    if (has_dialogue()) {
        process_allocator->release_object(dialogue);
        dialogue = nullptr;
        dialogue = nullptr;
    }
    if (!session.stage_restart_value() && !session.continuing_value()) {
        current_animation_pool->release_file_slot(6);
        message_file = nullptr;
        TH20_RELEASE_BYTES_AND_RESET(message_bytes);
        message_bytes = nullptr;
    }
}

} // namespace th20
