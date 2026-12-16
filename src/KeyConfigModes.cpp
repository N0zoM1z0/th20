#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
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

// Selectable virtual keys, in the order the key-config screen lists them.
std::uint8_t keyconfig_virtual_keys[72] = {
    VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2, VK_BACK, VK_TAB,
    VK_SHIFT, VK_CONTROL, VK_MENU, VK_ESCAPE, VK_SPACE, VK_PRIOR, VK_NEXT, VK_END,
    VK_HOME, VK_INSERT, VK_DELETE, '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', VK_OEM_1, VK_OEM_PLUS,
    VK_OEM_COMMA, VK_OEM_MINUS, VK_OEM_PERIOD, VK_OEM_2, VK_OEM_3, VK_OEM_4,
    VK_OEM_5, VK_OEM_6, VK_OEM_7, VK_OEM_8, VK_OEM_102, VK_OEM_102, VK_UP, VK_DOWN,
    VK_LEFT, VK_RIGHT
};

#define KEYCONFIG_FIXED_REPEAT(view, mask) (!(((view & 0x80000000u) != 0) || !process_input_views[view]) ? process_input_views[view]->repeated_or_pressed(mask) : 0)
#define KEYCONFIG_FIXED_PRESS(view, mask) (!(((view & 0x80000000u) != 0) || !process_input_views[view]) ? process_input_views[view]->pressed_bits(mask) : 0)
#define KEYCONFIG_SELECTED_REPEAT(mask) (selected_view < 0 || !process_input_views[selected_view] ? 0 : process_input_views[selected_view]->repeated_or_pressed(mask))

std::int32_t KeyConfigTaskInf::update_devices() {
    switch (substate) {
    case key_config_device_state::opening:
        cursor.set_count(3);
        cursor = selected_view;
        routing[0] = process_input_inf->routing_for_view(0);
        routing[1] = process_input_inf->routing_for_view(1);
        transition_timer = 0;
        change_substate(key_config_device_state::fading_in);
        [[fallthrough]];
    case key_config_device_state::fading_in:
        if (timer.greater_than(6)) {
            change_substate(key_config_device_state::selecting);
            if (refresh_devices) {
                process_input_inf->initialize_devices();
                refresh_devices = 0;
            }
        }
        break;
    case key_config_device_state::selecting:
        cursor.snapshot();
        if (KEYCONFIG_FIXED_REPEAT(2,0x10))
            cursor.prev(0);
        if (KEYCONFIG_FIXED_REPEAT(2,0x20))
            cursor.next(0);
        if (cursor.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move,0);
            shake_timer = 8;
        }
        switch (cursor.current_value()) {
        case key_config_device_entry::controller:
            if (KEYCONFIG_FIXED_PRESS(2,0x40)) {
                --routing[cursor.current_value()];
                if (routing[cursor.current_value()] < 0)
                    routing[cursor.current_value()] = process_input_inf->device_count() - 1;
                process_sound.request_effect(sound_effect::menu_cursor_move,0);
                shake_timer = 8;
            }
            if (KEYCONFIG_FIXED_PRESS(2,0x80)) {
                ++routing[cursor.current_value()];
                if (routing[cursor.current_value()] >= process_input_inf->device_count())
                    routing[cursor.current_value()] = 0;
                process_sound.request_effect(sound_effect::menu_cursor_move,0);
                shake_timer = 8;
            }
            process_input_inf->set_routing(0,routing[0]);
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                change_substate(key_config_device_state::entering_bindings);
                transition_timer = 0;
                process_sound.request_effect(sound_effect::menu_confirm,0);
                goto enter_bindings;
            }
            break;
        case key_config_device_entry::reset_all:
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                process_sound.request_effect(sound_effect::menu_confirm,0);
                process_input_inf->reset_bindings(0);
                process_input_inf->reset_bindings(1);
                process_graphics.configuration.bindings[0] = default_input_bindings;
                process_graphics.configuration.bindings[1] = default_input_bindings;
                process_input_inf->initialize_devices();
            }
            break;
        case key_config_device_entry::quit:
            if (KEYCONFIG_FIXED_PRESS(2,0x8010f)) {
                change_substate(key_config_device_state::leaving);
                process_sound.request_effect(sound_effect::menu_confirm,0);
                goto finish;
            }
            break;
        }
        break;
    case key_config_device_state::entering_bindings:
    enter_bindings:
        transition_timer++;
        if (timer.at_least(10)) {
            selected_view = cursor.current_value();
            cursor.save();
            change_mode(key_config_mode::bindings);
        }
        break;
    case key_config_device_state::leaving:
    finish:
        process_graphics.configuration.saved_view_devices.values[0] = process_input_inf->routing_for_view(0);
        process_graphics.configuration.saved_view_devices.values[1] = process_input_inf->routing_for_view(1);
        change_mode(key_config_mode::closing);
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
    case key_config_binding_state::opening:
        if (process_input_inf->selected_device(selected_view)->is_keyboard())
            cursor.set_count(9);
        else
            cursor.set_count(6);
        cursor = 0;
        transition_timer = 0;
        change_substate(key_config_binding_state::fading_in);
        copy_binding_to_edit(pad,&process_input_inf->bindings_for_view(selected_view)->pad);
        copy_binding_to_edit(alternate_pad,&process_input_inf->bindings_for_view(selected_view)->alternate_pad);
        copy_binding_to_edit(keyboard,&process_input_inf->bindings_for_view(selected_view)->keyboard);
        change_substate(key_config_binding_state::fading_in);
        [[fallthrough]];
    case key_config_binding_state::fading_in:
        if (timer.greater_than(6))
            change_substate(key_config_binding_state::binding);
        break;
    case key_config_binding_state::binding: {
        cursor.snapshot();
        std::uint8_t* raw = process_input_inf->selected_device(selected_view)->raw_buttons();
        int pressed = 0;
        if (process_input_inf->selected_device(selected_view)->is_keyboard()) {
            if (KEYCONFIG_FIXED_REPEAT(3,0x10))
                cursor.prev(0);
            if (KEYCONFIG_FIXED_REPEAT(3,0x20))
                cursor.next(0);
            if (cursor.changed()) {
                process_sound.request_effect(sound_effect::menu_cursor_move,0);
                shake_timer = 8;
            }
            for (int i = 0; i < 72; ++i) {
                if (raw[keyconfig_virtual_keys[i]] & 0x80)
                    pressed = 1;
            }
            switch (cursor.current_value()) {
            case keyboard_binding_entry::quit:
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
                            process_sound.request_effect(sound_effect::menu_confirm,0);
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
                process_sound.request_effect(sound_effect::menu_cursor_move,0);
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
            case pad_binding_entry::restore_defaults:
                if (pressed && timer.at_least(20)) {
                    copy_binding_to_edit(edited,defaults);
                    process_sound.request_effect(sound_effect::menu_confirm,0);
                    timer = 0;
                }
                break;
            case pad_binding_entry::quit:
            commit_bindings:
                if (pressed) {
                    copy_edit_to_binding(edited,stored);
                    process_graphics.configuration.bindings[selected_view].pad = process_input_inf->bindings_for_view(selected_view)->pad;
                    process_graphics.configuration.bindings[selected_view].alternate_pad = process_input_inf->bindings_for_view(selected_view)->alternate_pad;
                    process_graphics.configuration.bindings[selected_view].keyboard = process_input_inf->bindings_for_view(selected_view)->keyboard;
                    process_sound.request_effect(sound_effect::menu_cancel,0);
                    change_substate(key_config_binding_state::returning);
                }
                break;
            }
        }
        break;
    }
    case key_config_binding_state::returning:
        transition_timer++;
        if (timer.at_least(10)) {
            cursor.restore();
            change_mode(key_config_mode::device_select);
        }
        break;
    case key_config_binding_state::returning_immediately:
        cursor.restore();
        change_mode(key_config_mode::device_select);
        break;
    }
    return 1;
}
#undef KEYCONFIG_FIXED_REPEAT
#undef KEYCONFIG_FIXED_PRESS
#undef KEYCONFIG_SELECTED_REPEAT
}
