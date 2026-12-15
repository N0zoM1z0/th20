#include "SystemProtocol.hpp"
#include "KeyConfigTaskInf.hpp"
#include "InputInf.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern InputInf* process_input_inf;
// Default bindings, constructed by the static initializer at 0x004010F0.
InputBindings default_input_bindings;

InputDevice* InputInf::selected_device(std::int32_t view) {
    return &devices[view_devices[view]];
}

void InputInf::set_routing(std::int32_t view, std::int32_t device) {
    view_devices[view] = device;
}

void InputInf::reset_bindings(std::int32_t view) {
    bindings[view] = default_input_bindings;
}

std::int32_t InputInf::device_count() {
    return num_devices;
}

std::uint8_t* InputDevice::raw_buttons() {
    return &raw[0];
}

std::int32_t InputDevice::is_keyboard() {
    return kind == input_device_kind::keyboard ? 1 : 0;
}
std::int32_t InputDevice::is_directinput() {
    return kind == input_device_kind::direct_input ? 1 : 0;
}
std::int32_t InputDevice::is_xinput() {
    return kind == input_device_kind::xinput ? 1 : 0;
}

void copy_binding_to_edit(std::int16_t* destination, const InputBindingSlots* source) {
    destination[0] = source->slot0;
    destination[1] = source->slot1;
    destination[2] = source->slot2;
    destination[3] = source->slot3;
    destination[4] = source->slot4;
    destination[5] = source->slot5;
    destination[6] = source->slot6;
    destination[7] = source->slot7;
}

void copy_edit_to_binding(const std::int16_t* source, InputBindingSlots* destination) {
    destination->slot0 = source[0];
    destination->slot1 = source[1];
    destination->slot2 = source[2];
    destination->slot3 = source[3];
    destination->slot4 = source[4];
    destination->slot5 = source[5];
    destination->slot6 = source[6];
    destination->slot7 = source[7];
}

void KeyConfigTaskInf::assign_binding(std::int32_t slot, std::int32_t value) {
    std::int16_t* bindings;
    if (process_input_inf->selected_device(selected_view)->is_directinput())
        bindings = pad;
    else if (process_input_inf->selected_device(selected_view)->is_xinput())
        bindings = alternate_pad;
    else
        bindings = keyboard;
    if (bindings[slot] == value)
        return;
    for (int i = 0; i < (process_input_inf->selected_device(selected_view)->is_keyboard() ? 8 : 4); ++i) {
        if (i != slot && bindings[i] == value)
            bindings[i] = bindings[slot];
    }
    bindings[slot] = static_cast<std::int16_t>(value);
    process_sound.request_effect(sound_effect::menu_confirm, 0);
    shake_timer = 8;
}
}
