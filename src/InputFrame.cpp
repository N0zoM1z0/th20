#include "InputInf.hpp"
#include "LockRegistry.hpp"
#include <mutex>

namespace th20 {

// The two native startup array constructors each initialize four 0x2C0
// records. Frame polling snapshots the current records before device polling.
InputInf* process_input_inf = nullptr;
InputButtonState* process_input_views[4]{};
InputButtonState process_button_states[4];
InputButtonState previous_button_states[4];

InputButtonState* InputDevice::button_state() {
    return &buttons;
}

InputButtonState* InputInf::device_buttons(std::int32_t index) {
    return devices[index].button_state();
}

std::int32_t InputInf::poll_frame() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(15));
    for (std::int32_t index = 0; index < 4; ++index)
        previous_button_states[index] = process_button_states[index];

    for (std::int32_t index = 0; index < state_14; ++index)
        devices[index].poll();

    for (std::int32_t index = 0; index < 4; ++index) {
        if (!process_button_states[index].suppress_previous)
            process_button_states[index].previous = process_button_states[index].current;
        else
            process_button_states[index].previous = process_button_states[index].current & 0x3ef0300;
    }

    if (!process_button_states[0].suppress_previous)
        process_button_states[0].current = device_buttons(routing_2e24[0])->current;
    else
        process_button_states[0].current = device_buttons(routing_2e24[0])->current & 0x3ef0300;

    process_button_states[3].current = 0;
    for (std::int32_t index = 0; index < state_14; ++index) {
        if (index >= 1)
            process_button_states[3].current |= device_buttons(index)->current;
    }

    process_button_states[3].last_input_kind = state_18;
    routing_2e24[2] = state_18;
    process_button_states[2].current = device_buttons(0)->current | process_button_states[3].current;
    process_button_states[0].current = device_buttons(0)->current | process_button_states[3].current;
    for (std::int32_t index = 0; index < 4; ++index)
        process_button_states[index].update();

    ++state_10;
    return 1;
}

} // namespace th20
