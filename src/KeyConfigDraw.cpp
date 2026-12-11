#include "KeyConfigTaskInf.hpp"
#include "TextLine.hpp"
#include "InputInf.hpp"

namespace th20 {
extern InputInf* process_input_inf;
extern const char* keyconfig_device_names[2];
extern const char* keyconfig_pad_labels[6];
extern const char* keyconfig_keyboard_labels[9];
extern const char* keyconfig_pad_help[6];
extern const char* keyconfig_keyboard_help[9];
extern const float native_one;
const char* input_button_name(std::int32_t kind, std::int32_t index);
void style_menu_entry(Vector3*, std::int32_t, Cursor*, std::int32_t, std::int32_t);

std::int32_t KeyConfigTaskInf::draw_bindings() {
    current_ascii->set_font(7);
    Vector3 point = position;
    Vector3 saved;
    current_ascii->set_alignment(0,1);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    point.x += 168.0f;
    current_ascii->render_format(point,"Key Config");
    point.y += 28.0f;
    current_ascii->set_color(0xff808080);
    current_ascii->set_shadow_color(0xff000000);
    std::int16_t* edited;
    if (process_input_inf->selected_device(selected_view)->is_directinput()) {
        edited = pad;
        current_ascii->render_format(point,"DirectInput");
    } else if (process_input_inf->selected_device(selected_view)->is_xinput()) {
        edited = alternate_pad;
        current_ascii->render_format(point,"XInput");
    } else {
        edited = keyboard;
        current_ascii->render_format(point,"KeyBoard");
    }
    current_ascii->set_color(0xffffffff);
    point.x -= 140.0f;
    point.y += 28.0f;
    point.y += 22.0f;
    current_ascii->set_alignment(1,1);
    int count = process_input_inf->selected_device(selected_view)->is_keyboard() ? 9 : 6;
    for (int entry = 0; entry < count; ++entry) {
        saved = point;
        style_menu_entry(&point,entry,&cursor,0,shake_timer);
        current_ascii->render_format(point, process_input_inf->selected_device(selected_view)->is_keyboard() ?
            keyconfig_keyboard_labels[entry] : keyconfig_pad_labels[entry]);
        if (entry < (process_input_inf->selected_device(selected_view)->is_keyboard() ? count-1 : count-2)) {
            point.x += 260.0f;
            current_ascii->set_alignment(0,1);
            current_ascii->render_format(point,input_button_name(
                process_input_inf->selected_device(selected_view)->is_keyboard() ? 0 :
                process_input_inf->selected_device(selected_view)->is_directinput() ? 1 : 2,
                edited[entry]));
            current_ascii->set_alignment(1,1);
        }
        point = saved;
        point.y += 28.0f;
    }
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_field_1a1e4(3);
    current_ascii->set_color(0xffc0c080);
    current_ascii->set_field_1a1c8(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_alignment(0,0);
    if (process_input_inf->selected_device(selected_view)->is_directinput() ||
        process_input_inf->selected_device(selected_view)->is_xinput()) {
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+320.0f,0.0f),keyconfig_pad_help[cursor.current_value()]);
    } else {
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+360.0f,0.0f),"\x90""\xdd""\x92""\xe8""\x82""\xb7""\x82""\xe9""\x83""{\x83""^\x83""\x93""\x82""\xf0""\x8f""\x87""\x94""\xd4""\x82""\xc9""\x89""\x9f""\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+380.0f,0.0f),keyconfig_keyboard_help[cursor.current_value()]);
    }
    current_ascii->set_color(0xffffffff);
    current_ascii->set_scale(native_one,native_one);
    current_ascii->set_alignment(1,1);
    return 1;
}

std::int32_t KeyConfigTaskInf::draw_devices() {
    current_ascii->set_font(7);
    Vector3 point = position;
    Vector3 saved;
    current_ascii->set_alignment(0,1);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    point.x += 168.0f;
    current_ascii->render_format(point,"Controller Select");
    point.y += 56.0f;
    saved = point;
    style_menu_entry(&point,0,&cursor,transition_timer,shake_timer);
    if (process_input_inf->routing_for_view(0)<1) {
        current_ascii->render_format(point,"<%s> Setting",keyconfig_device_names[process_input_inf->routing_for_view(0)]);
    } else {
        current_ascii->render_format(point,"<%s%d> Setting",keyconfig_device_names[1],process_input_inf->routing_for_view(0));
    }
    saved.y += 28.0f;
    point = saved;
    current_ascii->set_color(0xffffffff);
    saved.y += 28.0f;
    point = saved;
    current_ascii->set_color(0xffffffff);
    style_menu_entry(&point,1,&cursor,transition_timer,shake_timer);
    current_ascii->render_format(point,"KeyConfig ALL Reset");
    saved.y += 28.0f;
    point = saved;
    current_ascii->set_color(0xffffffff);
    style_menu_entry(&point,2,&cursor,transition_timer,shake_timer);
    current_ascii->render_format(point,"Quit");
    saved.y += 64.0f;
    point = saved;
    current_ascii->set_color(0xffa0a0b0);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_alignment(1,1);
    current_ascii->set_field_1a1e4(3);
    current_ascii->set_color(0xffc0c080);
    current_ascii->set_field_1a1c8(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_alignment(0,0);
    switch (cursor.current_value()) {
    case 0:
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+320.0f,0.0f),"\x8d""\xb6""\x89""E\x82""\xc5""\x90""\xdd""\x92""\xe8""\x82""\xb7""\x82""\xe9""\x93""\xfc""\x97""\xcd""\x8b""@\x8a""\xed""\x82""\xf0""\x91""I\x91""\xf0""");
        break;
    case 1:
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+300.0f,0.0f),"\x83""{\x83""^\x83""\x93""\x90""\xdd""\x92""\xe8""\x82""\xf0""\x8f""\x89""\x8a""\xfa""\x90""\xdd""\x92""\xe8""\x82""\xc9""\x96""\xdf""\x82""\xb5""\x82""\xdc""\x82""\xb7""");
        break;
    case 2:
        current_ascii->render_japanese_format(Vector3(position.x+168.0f,position.y+300.0f,0.0f),"\x83""{\x83""^\x83""\x93""\x90""\xdd""\x92""\xe8""\x82""\xa9""\x82""\xe7""\x96""\xdf""\x82""\xe8""\x82""\xdc""\x82""\xb7""");
        break;
    }
    current_ascii->set_color(0xffffffff);
    current_ascii->set_scale(native_one,native_one);
    current_ascii->set_alignment(1,1);
    return 1;
}
}
