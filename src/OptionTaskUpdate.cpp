#include "OptionTaskInf.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include "NativeScreenEffect.hpp"

namespace th20 {
extern void* native_scene_task_5c4d28;
extern InputButtonState* process_input_views[4];
class KeyConfigTaskInf;
KeyConfigTaskInf* create_keyconfig_task(const Vector3* position);
void release_scene_task_4217c0(void* task);

#define OPTION_REPEAT(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->repeated_or_pressed(mask) : 0)
#define OPTION_PRESS(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(mask) : 0)

std::int32_t OptionTaskInf::update() {
    if (native_scene_task_5c4d28)
        return 1;
    switch (state) {
    case 0:
        cursor.set_count(6);
        cursor = 0;
        change_state(1);
        [[fallthrough]];
    case 1:
        if (timer.greater_than(6))
            change_state(2);
        break;
    case 2:
        cursor.snapshot();
        if (OPTION_REPEAT(0x10))
            cursor.prev(0);
        if (OPTION_REPEAT(0x20))
            cursor.next(0);
        if (cursor.changed()) {
            process_sound.request_effect(10, 0);
            shake_timer = 8;
        }
        if (cursor.selected(2) && timer.every(60))
            process_sound.request_effect(2, 0);
        if (OPTION_REPEAT(0x40)) {
            switch (cursor.current_value()) {
            case 1:
                if (static_cast<std::int8_t>(process_graphics.configuration.value_7e) < 5)
                    process_graphics.configuration.value_7e = 0;
                else
                    process_graphics.configuration.value_7e = static_cast<std::int8_t>(process_graphics.configuration.value_7e) - 5;
                apply_volume();
                break;
            case 2:
                if (static_cast<std::int8_t>(process_graphics.configuration.value_7f) < 5)
                    process_graphics.configuration.value_7f = 0;
                else
                    process_graphics.configuration.value_7f = static_cast<std::int8_t>(process_graphics.configuration.value_7f) - 5;
                apply_volume();
                break;
            case 0:
                screen_effect_default_425090(9, 10, 0, 0, 0);
                state = 4;
                timer = 0;
                switch (window_state.display_mode()) {
                case 3: window_state.set_display_mode(0); break;
                case 4: window_state.set_display_mode(1); break;
                case 5: window_state.set_display_mode(2); break;
                case 6: window_state.set_display_mode(2); break;
                case 7: window_state.set_display_mode(2); break;
                case 0: case 1: case 2: window_state.set_display_mode(9); break;
                case 9: window_state.set_display_mode(8); break;
                case 8:
                    switch (process_graphics.configuration.scale_choice) {
                    case 0: window_state.set_display_mode(3); break;
                    case 1: window_state.set_display_mode(4); break;
                    case 2: window_state.set_display_mode(5); break;
                    case 3: window_state.set_display_mode(6); break;
                    case 4: window_state.set_display_mode(7); break;
                    case 5: window_state.set_display_mode(5); break;
                    }
                    break;
                }
                break;
            }
        }
        if (OPTION_REPEAT(0x80)) {
            switch (cursor.current_value()) {
            case 1:
                process_graphics.configuration.value_7e = static_cast<std::int8_t>(process_graphics.configuration.value_7e) + 5;
                if (static_cast<std::int8_t>(process_graphics.configuration.value_7e) > 100)
                    process_graphics.configuration.value_7e = 100;
                apply_volume();
                break;
            case 2:
                process_graphics.configuration.value_7f = static_cast<std::int8_t>(process_graphics.configuration.value_7f) + 5;
                if (static_cast<std::int8_t>(process_graphics.configuration.value_7f) > 100)
                    process_graphics.configuration.value_7f = 100;
                apply_volume();
                break;
            case 0:
                screen_effect_default_425090(9, 10, 0, 0, 0);
                state = 4;
                timer = 0;
                switch (window_state.display_mode()) {
                case 3: case 4: case 5: case 6: case 7:
                    window_state.set_display_mode(8); break;
                case 8: window_state.set_display_mode(9); break;
                case 9:
                    switch (process_graphics.configuration.scale_choice) {
                    case 0: window_state.set_display_mode(0); break;
                    case 1: window_state.set_display_mode(1); break;
                    case 2: case 3: case 4: case 5: window_state.set_display_mode(2); break;
                    }
                    break;
                case 0: window_state.set_display_mode(3); break;
                case 1: window_state.set_display_mode(4); break;
                case 2:
                    switch (process_graphics.configuration.scale_choice) {
                    case 0: window_state.set_display_mode(3); break;
                    case 1: window_state.set_display_mode(4); break;
                    case 2: window_state.set_display_mode(5); break;
                    case 3: window_state.set_display_mode(6); break;
                    case 4: window_state.set_display_mode(7); break;
                    case 5: window_state.set_display_mode(5); break;
                    }
                    break;
                }
                break;
            }
        }
        if (OPTION_PRESS(0x106)) {
            if (cursor.current_value() == 5) {
                goto finish;
            } else {
                cursor = 5;
            }
        }
        if (field_9c && OPTION_PRESS(0x100))
            goto finish;
        if (OPTION_PRESS(0x80001)) {
            switch (cursor.current_value()) {
            case 4:
                process_graphics.configuration.value_7e = 100;
                process_graphics.configuration.value_7f = 80;
                process_sound.request_effect(7, 0);
                break;
            case 5:
            finish:
                process_sound.request_effect(9, 0);
                change_state(5);
                break;
            case 3:
                timer = 0;
                state = 3;
                flash_timer = 30;
                process_sound.request_effect(7, 0);
                break;
            }
        }
        break;
    case 4:
        if (timer.greater_than(3)) {
            window_state.set_device_reset(1);
            state = 2;
            timer = 0;
        }
        break;
    case 3:
        if (timer.greater_than(30)) {
            switch (cursor.current_value()) {
            case 3:
                create_keyconfig_task(&position);
                state = 0;
                break;
            }
        }
        break;
    case 5:
        if (timer.at_least(10)) {
            process_graphics.configuration.save();
            release_scene_task_4217c0(this);
            return 1;
        }
        break;
    }
    timer++;
    if (shake_timer.greater_than(0))
        shake_timer--;
    if (flash_timer.greater_than(0))
        flash_timer--;
    return 1;
}
#undef OPTION_REPEAT
#undef OPTION_PRESS
}
