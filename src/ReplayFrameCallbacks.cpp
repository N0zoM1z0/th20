#include "ReplayRecords.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "NativeWindowFrameClockView.hpp"
#include "PauseInf.hpp"

namespace th20 {
extern InputButtonState process_button_states[4];
extern InputButtonState* process_input_views[4];
extern void* native_scene_task_5c60bc;
// The device-clock getter folds with Motion::vector_38_x in the target.
float NativeFrameDeviceClockView::estimated_fps() const {
    return estimated_fps_value;
}

} // namespace th20

using namespace th20;

std::uint32_t ReplayInf::playback_stopped() { return (replay_flags.bits >> 1) & 1u; }

namespace th20 {

std::int32_t ReplayInputChunk::append_auxiliary(std::uint8_t amount) {
    *auxiliary_cursor = amount;
    ++auxiliary_cursor;
    return auxiliary_cursor - &auxiliary[0] >= 1200 ? 1 : 0;
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::play_frame() {
    if (!current_game_controller) return 1;
    if (playback_stopped()) return 1;
    // Native playback checks the slot frame counter before its index guard.
    if (stages[recording_index].field_14 < 0) {
        process_button_states[0].replay_current = 0;
        process_button_states[0].replay_pressed = 0;
        process_button_states[0].replay_released = 0;
        return 1;
    }
    if (recording_index >= 0) {
        process_button_states[0].replay_previous = process_button_states[0].replay_current;
        if (stages[recording_index].field_14 < stages[recording_index].state->button_count) {
            if (stages[recording_index].button_cursor->first == 0xffff &&
                stages[recording_index].button_cursor->second == 0xffff &&
                stages[recording_index].button_cursor->third == 0xffff) {
                process_button_states[0].replay_current = 0;
                process_button_states[0].replay_pressed = 0;
                process_button_states[0].replay_released = 0;
                static_cast<PauseInf*>(native_scene_task_5c60bc)->open_replay_result();
                recording_index = -1;
                return 1;
            }
            process_button_states[0].replay_current = stages[recording_index].button_cursor->first;
            process_button_states[0].replay_pressed = stages[recording_index].button_cursor->second;
            process_button_states[0].replay_released = stages[recording_index].button_cursor->third;
            process_button_states[0].update_replay();
            field_24c = *stages[recording_index].auxiliary_cursor;
            ++stages[recording_index].button_cursor;
            if (field_250 % 30 == 0) ++stages[recording_index].auxiliary_cursor;
        } else {
            process_button_states[0].replay_current = 0;
            process_button_states[0].replay_pressed = 0;
            process_button_states[0].replay_released = 0;
        }
        ++stages[recording_index].field_14;
    } else {
        process_button_states[0].replay_current = 0;
        process_button_states[0].replay_pressed = 0;
        process_button_states[0].replay_released = 0;
    }
    ++field_250;
    return 1;
}

std::int32_t ReplayInf::record_frame() {
    if (!current_game_controller) return 1;
    process_button_states[0].replay_previous = process_button_states[0].replay_current;
    process_button_states[0].replay_current = process_button_states[0].current & 0xffffu;
    process_button_states[0].update_replay();
    if (process_graphics.configuration.flags.bit8) {
        if ((!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->replay_current_bits(1) : 0) &&
            (!(((0 & 1) == 1) || !process_input_views[0]) ?
                process_input_views[0]->replay_held_frame_count(0) : 0) >= 10) {
            process_button_states[0].replay_current |= 8;
        }
    }
    if (field_250 < 0) return 1;
    if (field_250 % 30 == 0) {
        active_input->node_value()->append_auxiliary(native_frame_device_5c4a00->estimated_fps() + 0.5f >= 256.0f
            ? 0xff : static_cast<std::uint8_t>(static_cast<std::int32_t>(native_frame_device_5c4a00->estimated_fps() + 0.5f)));
    }
    if (active_input->node_value()->append_buttons(process_button_states[0].replay_current,
            process_button_states[0].replay_pressed, process_button_states[0].replay_released)) {
        active_input = append_chunk(session.clamped_field_1f4());
    }
    ++field_250;
    return 1;
}
