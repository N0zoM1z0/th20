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
    destination[0] = source->shot;
    destination[1] = source->bomb;
    destination[2] = source->focus;
    destination[3] = source->pause;
    destination[4] = source->up;
    destination[5] = source->down;
    destination[6] = source->left;
    destination[7] = source->right;
}

void copy_edit_to_binding(const std::int16_t* source, InputBindingSlots* destination) {
    destination->shot = source[0];
    destination->bomb = source[1];
    destination->focus = source[2];
    destination->pause = source[3];
    destination->up = source[4];
    destination->down = source[5];
    destination->left = source[6];
    destination->right = source[7];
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
