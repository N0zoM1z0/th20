#include "SystemProtocol.hpp"
#include "DialogueText.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "GameController.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"

namespace th20 {

namespace dialogue_frame {
void __fastcall play_text_ready_event(SprtID& handle) {
    handle.update_descendants_event(2);
}
}

std::uint32_t InputButtonState::replay_held_frame_count(std::uint32_t index) const {
    return replay_current_bits(1u << index) ? replay_held_frames[index] : 0;
}

void MsgInf::retire_box() {
    box.retire();
}

void MsgInf::size_box(float width, std::int32_t) {
    int ordinal = 0;
    SprtInf* child;
    do {
        child = box.find_child(-1, ordinal);
        if (child) {
            child->variables().float_var0 = width + 16.0f;
        }
        ++ordinal;
    } while (child);
}

void MsgInf::rebuild_box(float x, float y, float width, std::int32_t style) {
    retire_box();
    FVector position(x, y, 0.0f);
    box = current_front->front_animation_file()->spawn("front", style + 270, position, 0.0f, -1, nullptr);
    int ordinal = 0;
    SprtInf* child;
    do {
        child = box.find_child(-1, ordinal);
        if (child) {
            child->variables().float_var0 = width;
        }
        ++ordinal;
    } while (child);
    box_style = style;
}

void FrontInf::spawn_dialogue_marker() {
    dialogue_marker_handle = front_animation_file()->spawn("front", 48, -1, nullptr);
}

void GameInf::mark_dialogue_complete() {
    game_flags.bits |= game_flag::dialogue_complete;
}

} // namespace th20
