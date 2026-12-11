#include "NoticeInf.hpp"
#include "AnimationFile.hpp"
#include "NativeRendererFormattedTextView.hpp"
#include "NativeRendererTextureMemoryView.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "ItemResourceOwners.hpp"
#include "SoundInf.hpp"
#include "InputState.hpp"
#include "DiagnosticAllocator.hpp"
#include "Vector3.hpp"
#include <d3d9.h>

namespace th20 {

extern std::pmr::string notice_text[25][2];
extern InputButtonState* process_input_views[4];

void __fastcall clear_texture_surface_449d80(IDirect3DTexture9** texture);
void __fastcall cancel_animation_handle(const AnimationHandle&);
void format_notice_image(char*, const char*, ...);

std::int32_t NoticeInf::update() {
    // The original constructs this position at entry; no later read is
    // observed in the surviving state machine.
    Vector3 image_position(image_x, 0.0f, 0.0f);
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        switch (phase) {
        case 0:
            cursor.set_count(99);
            cursor = event;
            cursor.set_wrapping(1);
            clear_texture_surface_449d80(&notice_file->texture_record(1)->texture);
            phase = 1;
            process_sound.request_effect(83, 0);
        show_notice:
            phase = 4;
            spawn_notice(0);
            spawn_notice(4);
            spawn_notice(5);
            spawn_notice(6);
            if (cursor.at_least(1) && cursor.at_most(8)) {
                reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(1)));
            } else if (cursor.at_least(9) && cursor.at_most(16)) {
                reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(9)));
            } else if (cursor.at_least(17) && cursor.at_most(24)) {
                reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(17)));
            } else {
                reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str());
            }
            reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_centered_text_44add0(
                animations[6].resolve(), 0xffd080, 0, 8, 0, 0, [] {},
                notice_text[cursor.current_value()][1].c_str());
            timer = 0;
            format_notice_image(image_name, "notice_%.2d.png", cursor.current_value());
            goto phase_done;
            break;
        case 3: {
            { reinterpret_cast<NativeRendererTextureMemoryView*>(current_animation_pool)->refresh_texture(
                notice_file->texture_record(1), image_bytes, image_size, 1, 0, 0); }
            if (image_bytes) {
                process_allocator->release_bytes(image_bytes);
                image_bytes = nullptr;
            }
            image_bytes = nullptr;
            auto* file = notice_file;
            IDirect3DTexture9* texture = file->texture(1);
            texture->PreLoad();
            spawn_notice(0);
            spawn_notice(4);
            phase = 4;
            timer = 0;
            [[fallthrough]];
        }
        case 4:
            if (timer.less_than(20))
                break;
            if (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(0x80001) : 0) {
                state = 2;
                phase = 0;
                timer = 0;
                process_sound.request_effect(7, 0);
                cursor.next(0);
                interrupt_notice(4);
                interrupt_notice(0);
            }
            break;
        case 5:
            if (timer.at_least(20))
                goto show_notice;
            break;
        case 6: {
            auto* file = image_file;
            image_animation = file->spawn(nullptr, 1, -1, nullptr);
            phase = 7;
            timer = 0;
            [[fallthrough]];
        }
        case 7:
            if (timer.less_than(240))
                break;
            if ((!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(0x80001) : 0) &&
                cursor.current_value() > 0) {
                state = 3;
                phase = 0;
                timer = 0;
                process_sound.request_effect(7, 0);
                cursor.next(0);
                cancel_animation_handle(image_animation);
            }
            break;
        }
    phase_done:
        break;
    case 2:
        if (timer.at_least(30))
            finished_flag = 1;
        break;
    case 3:
        if (timer.at_least(240))
            finished_flag = 1;
        break;
    }
    timer++;
    return 1;
}
} // namespace th20
