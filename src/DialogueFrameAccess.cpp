#include "DialogueText.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "GameController.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"

namespace th20 {

namespace dialogue_frame {
void __fastcall play_text_ready_event(AnimationHandle& handle) {
    handle.update_descendants_event_44f0d0(2);
}
}

std::uint32_t InputButtonState::replay_held_frame_count(std::uint32_t index) const {
    return replay_current_bits(1u << index) ? retained_218[index] : 0;
}

void Dialogue::retire_box() {
    handle_6c.retire();
}

void Dialogue::size_box(float width, std::int32_t) {
    int ordinal = 0;
    Animation* child;
    do {
        child = handle_6c.find_child(-1, ordinal);
        if (child) {
            child->variables().field_10 = width + 16.0f;
        }
        ++ordinal;
    } while (child);
}

void Dialogue::rebuild_box(float x, float y, float width, std::int32_t style) {
    retire_box();
    Vector3 position(x, y, 0.0f);
    handle_6c = current_front->front_animation_file()->spawn("front", style + 270, position, 0.0f, -1, nullptr);
    int ordinal = 0;
    Animation* child;
    do {
        child = handle_6c.find_child(-1, ordinal);
        if (child) {
            child->variables().field_10 = width;
        }
        ++ordinal;
    } while (child);
    field_13c = style;
}

void FrontInf::spawn_dialogue_marker() {
    handle_104 = front_animation_file()->spawn("front", 48, -1, nullptr);
}

void GameController::mark_dialogue_complete() {
    game_flags.bits |= 0x20000u;
}

} // namespace th20
