#include "KeyConfigTaskInf.hpp"
#include "InputInf.hpp"
#include "Graphics.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern InputInf* process_input_inf;
extern InputButtonState* process_input_views[4];
extern InputBindings default_input_bindings;
void copy_binding_to_edit(std::int16_t*, const InputBindingSlots*);
void copy_edit_to_binding(const std::int16_t*, InputBindingSlots*);

// Native selectable virtual-key codes, not a synthetic ASCII mapping.
std::uint8_t keyconfig_virtual_keys[72] = {
    0x01,0x02,0x04,0x05,0x06,0x08,0x09,0x10,0x11,0x12,0x1b,0x20,
    0x21,0x22,0x23,0x24,0x2d,0x2e,0x30,0x31,0x32,0x33,0x34,0x35,
    0x36,0x37,0x38,0x39,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,
    0x49,0x4a,0x4b,0x4c,0x4d,0x4e,0x4f,0x50,0x51,0x52,0x53,0x54,
    0x55,0x56,0x57,0x58,0x59,0x5a,0xba,0xbb,0xbc,0xbd,0xbe,0xbf,
    0xc0,0xdb,0xdc,0xdd,0xde,0xdf,0xe2,0xe2,0x26,0x28,0x25,0x27
};

#define KEYCONFIG_FIXED_REPEAT(view, mask) (!(((view & 0x80000000u) != 0) || !process_input_views[view]) ? process_input_views[view]->repeated_or_pressed(mask) : 0)
#define KEYCONFIG_FIXED_PRESS(view, mask) (!(((view & 0x80000000u) != 0) || !process_input_views[view]) ? process_input_views[view]->pressed_bits(mask) : 0)
#define KEYCONFIG_SELECTED_REPEAT(mask) (selected_view < 0 || !process_input_views[selected_view] ? 0 : process_input_views[selected_view]->repeated_or_pressed(mask))

std::int32_t KeyConfigTaskInf::update_devices() {
    switch (substate) {
    case 0:
        cursor.set_count(3);
        cursor = selected_view;
        routing[0] = process_input_inf->routing_for_view(0);
        routing[1] = process_input_inf->routing_for_view(1);
        transition_timer = 0;
        change_substate(1);
        [[fallthrough]];
    case 1:
        if (timer.greater_than(6)) {
            change_substate(2);
            if (refresh_devices) {
                process_input_inf->initialize_devices();
                refresh_devices = 0;
            }
        }
        break;
    case 2:
        cursor.snapshot();
        if (KEYCONFIG_FIXED_REPEAT(2,0x10))
            cursor.prev(0);
        if (KEYCONFIG_FIXED_REPEAT(2,0x20))
            cursor.next(0);
        if (cursor.changed()) {
            process_sound.request_effect(10,0);
            shake_timer = 8;
        }
        switch (cursor.current_value()) {
        case 0:
            if (KEYCONFIG_FIXED_PRESS(2,0x40)) {
                --routing[cursor.current_value()];
                if (routing[cursor.current_value()] < 0)
                    routing[cursor.current_value()] = process_input_inf->device_count() - 1;
                process_sound.request_effect(10,0);
                shake_timer = 8;
            }
            if (KEYCONFIG_FIXED_PRESS(2,0x80)) {
                ++routing[cursor.current_value()];
                if (routing[cursor.current_value()] >= process_input_inf->device_count())
                    routing[cursor.current_value()] = 0;
                process_sound.request_effect(10,0);
                shake_timer = 8;
            }
            process_input_inf->set_routing(0,routing[0]);
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                change_substate(3);
                transition_timer = 0;
                process_sound.request_effect(7,0);
                goto enter_bindings;
            }
            break;
        case 1:
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                process_sound.request_effect(7,0);
                process_input_inf->reset_bindings(0);
                process_input_inf->reset_bindings(1);
                process_graphics.configuration.bindings[0] = default_input_bindings;
                process_graphics.configuration.bindings[1] = default_input_bindings;
                process_input_inf->initialize_devices();
            }
            break;
        case 2:
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                change_substate(4);
                process_sound.request_effect(7,0);
                goto finish;
            }
            break;
        }
        break;
    case 3:
    enter_bindings:
        transition_timer++;
        if (timer.at_least(10)) {
            selected_view = cursor.current_value();
            cursor.save();
            change_mode(2);
        }
        break;
    case 4:
    finish:
        process_graphics.configuration.saved_view_devices.values[0] = process_input_inf->routing_for_view(0);
        process_graphics.configuration.saved_view_devices.values[1] = process_input_inf->routing_for_view(1);
        change_mode(3);
        break;
    }
    return 1;
}

std::int32_t KeyConfigTaskInf::update_bindings() {
    std::int16_t* edited;
    InputBindingSlots* stored;
    const InputBindingSlots* defaults;
    if (process_input_inf->selected_device(selected_view)->is_directinput()) {
        edited = pad;
        stored = &process_input_inf->bindings_for_view(selected_view)->pad;
        defaults = &default_input_bindings.pad;
    } else if (process_input_inf->selected_device(selected_view)->is_xinput()) {
        edited = alternate_pad;
        stored = &process_input_inf->bindings_for_view(selected_view)->alternate_pad;
        defaults = &default_input_bindings.alternate_pad;
    } else {
        edited = keyboard;
        stored = &process_input_inf->bindings_for_view(selected_view)->keyboard;
        defaults = &default_input_bindings.keyboard;
    }
    switch (substate) {
    case 0:
        if (process_input_inf->selected_device(selected_view)->is_keyboard())
            cursor.set_count(9);
        else
            cursor.set_count(6);
        cursor = 0;
        transition_timer = 0;
        change_substate(1);
        copy_binding_to_edit(pad,&process_input_inf->bindings_for_view(selected_view)->pad);
        copy_binding_to_edit(alternate_pad,&process_input_inf->bindings_for_view(selected_view)->alternate_pad);
        copy_binding_to_edit(keyboard,&process_input_inf->bindings_for_view(selected_view)->keyboard);
        change_substate(1);
        [[fallthrough]];
    case 1:
        if (timer.greater_than(6))
            change_substate(2);
        break;
    case 2: {
        cursor.snapshot();
        std::uint8_t* raw = process_input_inf->selected_device(selected_view)->raw_buttons();
        int pressed = 0;
        if (process_input_inf->selected_device(selected_view)->is_keyboard()) {
            if (KEYCONFIG_FIXED_REPEAT(3,0x10))
                cursor.prev(0);
            if (KEYCONFIG_FIXED_REPEAT(3,0x20))
                cursor.next(0);
            if (cursor.changed()) {
                process_sound.request_effect(10,0);
                shake_timer = 8;
            }
            for (int i = 0; i < 72; ++i) {
                if (raw[keyconfig_virtual_keys[i]] & 0x80)
                    pressed = 1;
            }
            switch (cursor.current_value()) {
            case 8:
                if (KEYCONFIG_FIXED_REPEAT(3,0x80001))
                    pressed = 1;
                if (timer.at_least(15)) {
                    goto commit_bindings;
                }
                break;
            default:
                if (timer.at_least(15)) {
                    for (int i = 0; i < 72; ++i) {
                        if (raw[keyconfig_virtual_keys[i]] & 0x80) {
                            assign_binding(cursor.current_value(),keyconfig_virtual_keys[i]);
                            timer = 0;
                            cursor.next(0);
                            process_sound.request_effect(7,0);
                            shake_timer = 8;
                            break;
                        }
                    }
                }
                break;
            }
        } else {
            if (KEYCONFIG_SELECTED_REPEAT(0x10))
                cursor.prev(0);
            if (KEYCONFIG_SELECTED_REPEAT(0x20))
                cursor.next(0);
            if (cursor.changed()) {
                process_sound.request_effect(10,0);
                shake_timer = 8;
            }
            for (int i = 0; i < 31; ++i) {
                if (raw[i] & 0x80)
                    pressed = 1;
            }
            switch (cursor.current_value()) {
            default:
                for (int i = 0; i < 31; ++i) {
                    if (raw[i] & 0x80) {
                        assign_binding(cursor.current_value(),i);
                        break;
                    }
                }
                break;
            case 4:
                if (pressed && timer.at_least(20)) {
                    copy_binding_to_edit(edited,defaults);
                    process_sound.request_effect(7,0);
                    timer = 0;
                }
                break;
            case 5:
            commit_bindings:
                if (pressed) {
                    copy_edit_to_binding(edited,stored);
                    process_graphics.configuration.bindings[selected_view].pad = process_input_inf->bindings_for_view(selected_view)->pad;
                    process_graphics.configuration.bindings[selected_view].alternate_pad = process_input_inf->bindings_for_view(selected_view)->alternate_pad;
                    process_graphics.configuration.bindings[selected_view].keyboard = process_input_inf->bindings_for_view(selected_view)->keyboard;
                    process_sound.request_effect(9,0);
                    change_substate(3);
                }
                break;
            }
        }
        break;
    }
    case 3:
        transition_timer++;
        if (timer.at_least(10)) {
            cursor.restore();
            change_mode(1);
        }
        break;
    case 4:
        cursor.restore();
        change_mode(1);
        break;
    }
    return 1;
}
#undef KEYCONFIG_FIXED_REPEAT
#undef KEYCONFIG_FIXED_PRESS
#undef KEYCONFIG_SELECTED_REPEAT
}
