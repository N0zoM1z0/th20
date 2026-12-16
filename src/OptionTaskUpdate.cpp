#include "AnimationProtocol.hpp"
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "OptionTaskInf.hpp"
#include "KeyConfigTaskInf.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include "ScreenInf.hpp"

namespace th20 {
extern InputButtonState* process_input_views[4];
void release_scene_task(void* task);

#define OPTION_REPEAT(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->repeated_or_pressed(mask) : 0)
#define OPTION_PRESS(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(mask) : 0)

std::int32_t OptionTaskInf::update() {
    if (current_keyconfig)
        return chain_action::continue_chain;
    switch (state) {
    case option_state::opening:
        cursor.set_count(6);
        cursor = 0;
        change_state(option_state::fading_in);
        [[fallthrough]];
    case option_state::fading_in:
        if (timer.greater_than(6))
            change_state(option_state::selecting);
        break;
    case option_state::selecting:
        cursor.snapshot();
        if (OPTION_REPEAT(0x10))
            cursor.prev(0);
        if (OPTION_REPEAT(0x20))
            cursor.next(0);
        if (cursor.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
            shake_timer = 8;
        }
        if (cursor.selected(2) && timer.every(60))
            process_sound.request_effect(sound_effect::player_death, 0);
        if (OPTION_REPEAT(0x40)) {
            switch (cursor.current_value()) {
            case option_entry::music_volume:
                if (static_cast<std::int8_t>(process_graphics.configuration.music_volume) < 5)
                    process_graphics.configuration.music_volume = 0;
                else
                    process_graphics.configuration.music_volume = static_cast<std::int8_t>(process_graphics.configuration.music_volume) - 5;
                apply_volume();
                break;
            case option_entry::effect_volume:
                if (static_cast<std::int8_t>(process_graphics.configuration.effect_volume) < 5)
                    process_graphics.configuration.effect_volume = 0;
                else
                    process_graphics.configuration.effect_volume = static_cast<std::int8_t>(process_graphics.configuration.effect_volume) - 5;
                apply_volume();
                break;
            case option_entry::display_mode:
                screen_effect_default(screen_effect::blackout, 10, 0, 0, 0);
                state = option_state::resetting_device;
                timer = 0;
                switch (window_state.display_mode()) {
                case display_mode::windowed_small: window_state.set_display_mode(display_mode::fullscreen_small); break;
                case display_mode::windowed_medium: window_state.set_display_mode(display_mode::fullscreen_medium); break;
                case display_mode::windowed_large: window_state.set_display_mode(display_mode::fullscreen_large); break;
                case display_mode::windowed_extra_large: window_state.set_display_mode(display_mode::fullscreen_large); break;
                case display_mode::windowed_huge: window_state.set_display_mode(display_mode::fullscreen_large); break;
                case display_mode::fullscreen_small: case display_mode::fullscreen_medium: case display_mode::fullscreen_large: window_state.set_display_mode(display_mode::desktop_stretched); break;
                case display_mode::desktop_stretched: window_state.set_display_mode(display_mode::desktop_snapped); break;
                case display_mode::desktop_snapped:
                    switch (process_graphics.configuration.scale_choice) {
                    case scale_choice::standard: window_state.set_display_mode(display_mode::windowed_small); break;
                    case scale_choice::medium: window_state.set_display_mode(display_mode::windowed_medium); break;
                    case scale_choice::large: window_state.set_display_mode(display_mode::windowed_large); break;
                    case scale_choice::extra_large: window_state.set_display_mode(display_mode::windowed_extra_large); break;
                    case scale_choice::huge: window_state.set_display_mode(display_mode::windowed_huge); break;
                    case scale_choice::desktop: window_state.set_display_mode(display_mode::windowed_large); break;
                    }
                    break;
                }
                break;
            }
        }
        if (OPTION_REPEAT(0x80)) {
            switch (cursor.current_value()) {
            case option_entry::music_volume:
                process_graphics.configuration.music_volume = static_cast<std::int8_t>(process_graphics.configuration.music_volume) + 5;
                if (static_cast<std::int8_t>(process_graphics.configuration.music_volume) > 100)
                    process_graphics.configuration.music_volume = 100;
                apply_volume();
                break;
            case option_entry::effect_volume:
                process_graphics.configuration.effect_volume = static_cast<std::int8_t>(process_graphics.configuration.effect_volume) + 5;
                if (static_cast<std::int8_t>(process_graphics.configuration.effect_volume) > 100)
                    process_graphics.configuration.effect_volume = 100;
                apply_volume();
                break;
            case option_entry::display_mode:
                screen_effect_default(screen_effect::blackout, 10, 0, 0, 0);
                state = option_state::resetting_device;
                timer = 0;
                switch (window_state.display_mode()) {
                case display_mode::windowed_small: case display_mode::windowed_medium: case display_mode::windowed_large: case display_mode::windowed_extra_large: case display_mode::windowed_huge:
                    window_state.set_display_mode(display_mode::desktop_snapped); break;
                case display_mode::desktop_snapped: window_state.set_display_mode(display_mode::desktop_stretched); break;
                case display_mode::desktop_stretched:
                    switch (process_graphics.configuration.scale_choice) {
                    case scale_choice::standard: window_state.set_display_mode(display_mode::fullscreen_small); break;
                    case scale_choice::medium: window_state.set_display_mode(display_mode::fullscreen_medium); break;
                    case scale_choice::large: case scale_choice::extra_large: case scale_choice::huge: case scale_choice::desktop: window_state.set_display_mode(display_mode::fullscreen_large); break;
                    }
                    break;
                case display_mode::fullscreen_small: window_state.set_display_mode(display_mode::windowed_small); break;
                case display_mode::fullscreen_medium: window_state.set_display_mode(display_mode::windowed_medium); break;
                case display_mode::fullscreen_large:
                    switch (process_graphics.configuration.scale_choice) {
                    case scale_choice::standard: window_state.set_display_mode(display_mode::windowed_small); break;
                    case scale_choice::medium: window_state.set_display_mode(display_mode::windowed_medium); break;
                    case scale_choice::large: window_state.set_display_mode(display_mode::windowed_large); break;
                    case scale_choice::extra_large: window_state.set_display_mode(display_mode::windowed_extra_large); break;
                    case scale_choice::huge: window_state.set_display_mode(display_mode::windowed_huge); break;
                    case scale_choice::desktop: window_state.set_display_mode(display_mode::windowed_large); break;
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
        if (opened_from_pause && OPTION_PRESS(0x100))
            goto finish;
        if (OPTION_PRESS(0x80001)) {
            switch (cursor.current_value()) {
            case option_entry::restore_defaults:
                process_graphics.configuration.music_volume = 100;
                process_graphics.configuration.effect_volume = 80;
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                break;
            case option_entry::back:
            finish:
                process_sound.request_effect(sound_effect::menu_cancel, 0);
                change_state(option_state::closing);
                break;
            case option_entry::key_config:
                timer = 0;
                state = option_state::opening_key_config;
                flash_timer = 30;
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                break;
            }
        }
        break;
    case option_state::resetting_device:
        if (timer.greater_than(3)) {
            window_state.set_device_reset(1);
            state = option_state::selecting;
            timer = 0;
        }
        break;
    case option_state::opening_key_config:
        if (timer.greater_than(30)) {
            switch (cursor.current_value()) {
            case option_entry::key_config:
                create_keyconfig_task(&position);
                state = option_state::opening;
                break;
            }
        }
        break;
    case option_state::closing:
        if (timer.at_least(10)) {
            process_graphics.configuration.save();
            release_scene_task(this);
            return chain_action::continue_chain;
        }
        break;
    }
    timer++;
    if (shake_timer.greater_than(0))
        shake_timer--;
    if (flash_timer.greater_than(0))
        flash_timer--;
    return chain_action::continue_chain;
}
#undef OPTION_REPEAT
#undef OPTION_PRESS
}
