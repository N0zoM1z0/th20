#include "SystemProtocol.hpp"
#include "InputInf.hpp"
#include "LockRegistry.hpp"
#include <mutex>

namespace th20 {

// Each button-state array holds four 0x2C0-byte records. Frame polling
// snapshots the current records before polling the devices.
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

    for (std::int32_t index = 0; index < num_devices; ++index)
        devices[index].poll();

    for (std::int32_t index = 0; index < 4; ++index) {
        if (!process_button_states[index].suppress_previous)
            process_button_states[index].previous = process_button_states[index].current;
        else
            process_button_states[index].previous = process_button_states[index].current & input_button::system_buttons;
    }

    if (!process_button_states[0].suppress_previous)
        process_button_states[0].current = device_buttons(view_devices[0])->current;
    else
        process_button_states[0].current = device_buttons(view_devices[0])->current & input_button::system_buttons;

    process_button_states[3].current = 0;
    for (std::int32_t index = 0; index < num_devices; ++index) {
        if (index >= 1)
            process_button_states[3].current |= device_buttons(index)->current;
    }

    process_button_states[3].last_input_kind = last_input_kind;
    view_devices[2] = last_input_kind;
    process_button_states[2].current = device_buttons(0)->current | process_button_states[3].current;
    process_button_states[0].current = device_buttons(0)->current | process_button_states[3].current;
    for (std::int32_t index = 0; index < 4; ++index)
        process_button_states[index].update();

    ++poll_count;
    return 1;
}

} // namespace th20
