#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "FPSInf.hpp"
#include "PauseInf.hpp"

namespace th20 {
extern InputButtonState process_button_states[4];
extern InputButtonState* process_input_views[4];
} // namespace th20

using namespace th20;

float FPSInf::estimated_fps() const {
    return estimated_fps_value;
}


std::uint32_t ReplayInf::playback_stopped() { return (replay_flags.bits >> replay_flag::stopped_bit) & 1u; }

namespace th20 {

std::int32_t ReplayRecDataInf::append_auxiliary(std::uint8_t amount) {
    *auxiliary_cursor = amount;
    ++auxiliary_cursor;
    return auxiliary_cursor - &auxiliary[0] >= 1200 ? 1 : 0;
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::play_frame() {
    if (!current_game_controller) return chain_action::continue_chain;
    if (playback_stopped()) return chain_action::continue_chain;
    // Playback checks the slot frame counter before its index guard.
    if (stages[recording_index].frame_index < 0) {
        process_button_states[0].replay_current = 0;
        process_button_states[0].replay_pressed = 0;
        process_button_states[0].replay_released = 0;
        return chain_action::continue_chain;
    }
    if (recording_index >= 0) {
        process_button_states[0].replay_previous = process_button_states[0].replay_current;
        if (stages[recording_index].frame_index < stages[recording_index].state->button_count) {
            if (stages[recording_index].button_cursor->first == 0xffff &&
                stages[recording_index].button_cursor->second == 0xffff &&
                stages[recording_index].button_cursor->third == 0xffff) {
                process_button_states[0].replay_current = 0;
                process_button_states[0].replay_pressed = 0;
                process_button_states[0].replay_released = 0;
                current_pause->open_replay_result();
                recording_index = -1;
                return chain_action::continue_chain;
            }
            process_button_states[0].replay_current = stages[recording_index].button_cursor->first;
            process_button_states[0].replay_pressed = stages[recording_index].button_cursor->second;
            process_button_states[0].replay_released = stages[recording_index].button_cursor->third;
            process_button_states[0].update_replay();
            recorded_fps = *stages[recording_index].auxiliary_cursor;
            ++stages[recording_index].button_cursor;
            if (frame_count % 30 == 0) ++stages[recording_index].auxiliary_cursor;
        } else {
            process_button_states[0].replay_current = 0;
            process_button_states[0].replay_pressed = 0;
            process_button_states[0].replay_released = 0;
        }
        ++stages[recording_index].frame_index;
    } else {
        process_button_states[0].replay_current = 0;
        process_button_states[0].replay_pressed = 0;
        process_button_states[0].replay_released = 0;
    }
    ++frame_count;
    return chain_action::continue_chain;
}

std::int32_t ReplayInf::record_frame() {
    if (!current_game_controller) return chain_action::continue_chain;
    process_button_states[0].replay_previous = process_button_states[0].replay_current;
    process_button_states[0].replay_current = process_button_states[0].current & input_button::recorded_buttons;
    process_button_states[0].update_replay();
    if (process_graphics.configuration.flags.hold_shot_to_focus) {
        if ((!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->replay_current_bits(1) : 0) &&
            (!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->replay_held_frame_count(input_button::shot_bit) : 0) >= 10) {
            process_button_states[0].replay_current |= input_button::focus;
        }
    }
    if (frame_count < 0) return chain_action::continue_chain;
    if (frame_count % 30 == 0) {
        active_input->node_value()->append_auxiliary(current_fps->estimated_fps() + 0.5f >= 256.0f
            ? 0xff : static_cast<std::uint8_t>(static_cast<std::int32_t>(current_fps->estimated_fps() + 0.5f)));
    }
    if (active_input->node_value()->append_buttons(process_button_states[0].replay_current,
            process_button_states[0].replay_pressed, process_button_states[0].replay_released)) {
        active_input = append_chunk(session.clamped_stage());
    }
    ++frame_count;
    return chain_action::continue_chain;
}
