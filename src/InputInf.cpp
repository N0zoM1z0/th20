// InputInf view, routing, binding and DirectInput accessors.
#include "InputInf.hpp"

namespace th20 {
// Called from the polling path; shares its body (0x0041DE90) with an
// interpolation setter.
void InputInf::set_last_input_kind(std::int32_t kind) {
    last_input_kind = static_cast<std::uint32_t>(kind);
}

std::int32_t InputInf::for_view(std::int32_t logical_index) {
    return logical_views[logical_index];
}
// View 1 has no routing (-1); other views use the table at +0x2E24.
std::int32_t InputInf::routing_for_view(std::int32_t view) const {
    return view == 1 ? -1 : view_devices[view];
}

// Used by InputDevice::poll.
InputBindings* InputInf::bindings_for_view(std::int32_t view) {
    return &bindings[view];
}

// Pad device pointer and slot accessors for the array at +0x2E14.
IDirectInputDevice8W* InputInf::pad_device(std::int32_t index) const {
    return pad_devices[index];
}

IDirectInputDevice8W** InputInf::pad_device_slot(std::int32_t index) {
    return &pad_devices[index];
}

// DirectInput interface accessors for +0x1C. The slot getter is 0x00421830;
// the getter and setter share bodies with identical functions elsewhere.
IDirectInput8W* InputInf::direct_input_handle() const {
    return direct_input;
}

IDirectInput8W** InputInf::direct_input_handle_slot() {
    return &direct_input;
}

void InputInf::set_direct_input_handle(IDirectInput8W* value) {
    direct_input = value;
}


IDirectInputDevice8W* InputInf::keyboard_device() { return keyboard_input_device; }
} // namespace th20
