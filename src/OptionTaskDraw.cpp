#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "OptionTaskInf.hpp"
#include "KeyConfigTaskInf.hpp"
#include "TextLine.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"

namespace th20 {
extern const char* option_labels[6];
extern const char* option_display_descriptions[10];
void style_menu_entry(FVector*, std::int32_t, Cursor*, std::int32_t, std::int32_t);

std::int32_t OptionTaskInf::draw() {
    if (current_keyconfig)
        return chain_action::continue_chain;
    current_ascii->set_font(7);
    FVector point = position;
    FVector saved;
    current_ascii->set_alignment(0, 1);
    point.x += 168.0f;
    current_ascii->set_color(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->render_format(point, "Option");
    point.y += 28.0f;
    current_ascii->set_color(0xffffffff);
    point.x -= 168.0f;
    point.y += 12.0f;
    current_ascii->set_alignment(1, 1);
    for (int entry = option_entry::display_mode; entry < 6; ++entry) {
        saved = point;
        style_menu_entry(&point, entry, &cursor, flash_timer, shake_timer);
        current_ascii->render_format(point, option_labels[entry]);
        point.x += 240.0f;
        current_ascii->set_alignment(0, 1);
        switch (entry) {
        case option_entry::display_mode:
            switch (window_state.display_mode()) {
            case display_mode::windowed_small: case display_mode::windowed_medium: case display_mode::windowed_large: case display_mode::windowed_extra_large: case display_mode::windowed_huge:
                current_ascii->render_format(point, "Window");
                break;
            case display_mode::fullscreen_small: case display_mode::fullscreen_medium: case display_mode::fullscreen_large:
                current_ascii->render_format(point, "FullScreen");
                break;
            case display_mode::desktop_snapped:
                current_ascii->render_format(point, "BorderlessDBD");
                break;
            case display_mode::desktop_stretched:
                current_ascii->render_format(point, "Borderless");
                break;
            }
            break;
        case option_entry::music_volume:
            current_ascii->render_format(point, "%d%%", static_cast<std::int8_t>(process_graphics.configuration.music_volume));
            break;
        case option_entry::effect_volume:
            current_ascii->render_format(point, "%d%%", static_cast<std::int8_t>(process_graphics.configuration.effect_volume));
            break;
        }
        current_ascii->set_alignment(1, 1);
        point = saved;
        point.y += 28.0f;
    }
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_japanese_font(3);
    current_ascii->set_color(0xffc0c080);
    current_ascii->set_text_color(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_alignment(0, 0);
    switch (cursor.current_value()) {
    case option_entry::display_mode:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x89""\xe6""\x96""\xca""\x82""\xcc""\x90""\xdd""\x92""\xe8""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 320.0f, 0.0f), option_display_descriptions[window_state.display_mode()]);
        break;
    case option_entry::music_volume:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x89""\xb9""\x8a""y\x82""\xcc""\x89""\xb9""\x97""\xca""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case option_entry::effect_volume:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x8c""\xf8""\x89""\xca""\x89""\xb9""\x82""\xcc""\x89""\xb9""\x97""\xca""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case option_entry::key_config:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x83""R\x83""\x93""\x83""g\x83""\x8d""\x81""[\x83""\x89""\x81""[\x82""\xcc""\x90""\xdd""\x92""\xe8""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case option_entry::restore_defaults:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x8f""\x89""\x8a""\xfa""\x90""\xdd""\x92""\xe8""\x82""\xc9""\x96""\xdf""\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case option_entry::back:
        current_ascii->JPrintf(FVector(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x90""\xdd""\x92""\xe8""\x89""\xe6""\x96""\xca""\x82""\xa9""\x82""\xe7""\x96""\xdf""\x82""\xe8""\x82""\xdc""\x82""\xb7""");
        break;
    }
    current_ascii->set_color(0xffffffff);
    current_ascii->set_scale(1.0f, 1.0f);
    current_ascii->set_alignment(1, 1);
    return chain_action::continue_chain;
}
}
