#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "NoticeInf.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "ItemResourceOwners.hpp"
#include "SoundInf.hpp"
#include "InputState.hpp"
#include "DiagnosticAllocator.hpp"
#include "Vector3.hpp"
#include <d3d9.h>

namespace th20 {

extern std::pmr::string notice_text[25][2];
extern InputButtonState* process_input_views[4];

void __fastcall clear_texture_surface(IDirect3DTexture9** texture);
void __fastcall cancel_animation_handle(const SprtID&);
void format_notice_image(char*, const char*, ...);

std::int32_t NoticeInf::Calc() {
    // The original constructs this position at entry; no later read is
    // observed in the surviving state machine.
    FVector image_position(image_x, 0.0f, 0.0f);
    switch (state) {
    case popup_state::starting:
        state = popup_state::running;
        break;
    case popup_state::running:
        switch (phase) {
        case notice_phase::opening:
            cursor.set_count(99);
            cursor = event;
            cursor.set_wrapping(1);
            clear_texture_surface(&notice_file->texture_record(1)->texture);
            phase = notice_phase::opened;
            process_sound.request_effect(sound_effect::notice_popup, 0);
        show_notice:
            phase = notice_phase::showing;
            spawn_notice(0);
            spawn_notice(4);
            spawn_notice(5);
            spawn_notice(6);
            if (cursor.at_least(1) && cursor.at_most(8)) {
                current_animation_pool->draw_centered_text(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(1)));
            } else if (cursor.at_least(9) && cursor.at_most(16)) {
                current_animation_pool->draw_centered_text(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(9)));
            } else if (cursor.at_least(17) && cursor.at_most(24)) {
                current_animation_pool->draw_centered_text(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str(), stone_menu_info()->stone_name(cursor.minus(17)));
            } else {
                current_animation_pool->draw_centered_text(
                    animations[5].resolve(), 0xffd080, 0, 7, 0, 0, [] {},
                    notice_text[cursor.current_value()][0].c_str());
            }
            current_animation_pool->draw_centered_text(
                animations[6].resolve(), 0xffd080, 0, 8, 0, 0, [] {},
                notice_text[cursor.current_value()][1].c_str());
            timer = 0;
            format_notice_image(image_name, "notice_%.2d.png", cursor.current_value());
            goto phase_done;
            break;
        case notice_phase::image_loaded: {
            { current_animation_pool->refresh_texture(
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
            phase = notice_phase::showing;
            timer = 0;
            [[fallthrough]];
        }
        case notice_phase::showing:
            if (timer.less_than(20))
                break;
            if (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(input_button::confirm) : 0) {
                state = popup_state::closing;
                phase = notice_phase::opening;
                timer = 0;
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                cursor.next(0);
                interrupt_notice(4);
                interrupt_notice(0);
            }
            break;
        case notice_phase::turning:
            if (timer.at_least(20))
                goto show_notice;
            break;
        case notice_phase::image_opening: {
            auto* file = image_file;
            image_animation = file->spawn(nullptr, 1, -1, nullptr);
            phase = notice_phase::image_showing;
            timer = 0;
            [[fallthrough]];
        }
        case notice_phase::image_showing:
            if (timer.less_than(240))
                break;
            if ((!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(input_button::confirm) : 0) &&
                cursor.current_value() > 0) {
                state = popup_state::closing_image;
                phase = notice_phase::opening;
                timer = 0;
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                cursor.next(0);
                cancel_animation_handle(image_animation);
            }
            break;
        }
    phase_done:
        break;
    case popup_state::closing:
        if (timer.at_least(30))
            finished_flag = 1;
        break;
    case popup_state::closing_image:
        if (timer.at_least(240))
            finished_flag = 1;
        break;
    }
    timer++;
    return chain_action::continue_chain;
}
} // namespace th20
