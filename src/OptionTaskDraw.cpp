#include "OptionTaskInf.hpp"
#include "TextLine.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"

namespace th20 {
extern void* native_scene_task_5c4d28;
extern const char* option_labels[6];
extern const char* option_display_descriptions[10];
extern const float native_one;
void style_menu_entry(Vector3*, std::int32_t, Cursor*, std::int32_t, std::int32_t);

std::int32_t OptionTaskInf::draw() {
    if (native_scene_task_5c4d28)
        return 1;
    current_ascii->set_font(7);
    Vector3 point = position;
    Vector3 saved;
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
    for (int entry = 0; entry < 6; ++entry) {
        saved = point;
        style_menu_entry(&point, entry, &cursor, flash_timer, shake_timer);
        current_ascii->render_format(point, option_labels[entry]);
        point.x += 240.0f;
        current_ascii->set_alignment(0, 1);
        switch (entry) {
        case 0:
            switch (window_state.display_mode()) {
            case 3: case 4: case 5: case 6: case 7:
                current_ascii->render_format(point, "Window");
                break;
            case 0: case 1: case 2:
                current_ascii->render_format(point, "FullScreen");
                break;
            case 8:
                current_ascii->render_format(point, "BorderlessDBD");
                break;
            case 9:
                current_ascii->render_format(point, "Borderless");
                break;
            }
            break;
        case 1:
            current_ascii->render_format(point, "%d%%", static_cast<std::int8_t>(process_graphics.configuration.value_7e));
            break;
        case 2:
            current_ascii->render_format(point, "%d%%", static_cast<std::int8_t>(process_graphics.configuration.value_7f));
            break;
        }
        current_ascii->set_alignment(1, 1);
        point = saved;
        point.y += 28.0f;
    }
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_field_1a1e4(3);
    current_ascii->set_color(0xffc0c080);
    current_ascii->set_field_1a1c8(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_alignment(0, 0);
    switch (cursor.current_value()) {
    case 0:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x89""\xe6""\x96""\xca""\x82""\xcc""\x90""\xdd""\x92""\xe8""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 320.0f, 0.0f), option_display_descriptions[window_state.display_mode()]);
        break;
    case 1:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x89""\xb9""\x8a""y\x82""\xcc""\x89""\xb9""\x97""\xca""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case 2:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x8c""\xf8""\x89""\xca""\x89""\xb9""\x82""\xcc""\x89""\xb9""\x97""\xca""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case 3:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x83""R\x83""\x93""\x83""g\x83""\x8d""\x81""[\x83""\x89""\x81""[\x82""\xcc""\x90""\xdd""\x92""\xe8""\x82""\xf0""\x95""\xcf""\x8d""X\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case 4:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x8f""\x89""\x8a""\xfa""\x90""\xdd""\x92""\xe8""\x82""\xc9""\x96""\xdf""\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case 5:
        current_ascii->render_japanese_format(Vector3(position.x + 168.0f, position.y + 300.0f, 0.0f), "\x90""\xdd""\x92""\xe8""\x89""\xe6""\x96""\xca""\x82""\xa9""\x82""\xe7""\x96""\xdf""\x82""\xe8""\x82""\xdc""\x82""\xb7""");
        break;
    }
    current_ascii->set_color(0xffffffff);
    current_ascii->set_scale(native_one, native_one);
    current_ascii->set_alignment(1, 1);
    return 1;
}
}
