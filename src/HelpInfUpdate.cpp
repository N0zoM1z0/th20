#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "HelpInf.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include "DiagnosticAllocator.hpp"
#include <d3d9.h>

namespace th20 {
extern InputButtonState* process_input_views[4];
void __fastcall clear_texture_surface(IDirect3DTexture9** texture_slot);
void format_notice_image(char*, const char*, ...);
void load_help_image(void*);

#define HELP_REPEAT(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->repeated_or_pressed(mask) : 0)
#define HELP_PRESS(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(mask) : 0)

std::int32_t HelpInf::update() {
    FVector position(image_x,0.0f,0.0f);
    switch (state) {
    case popup_state::starting:
        state = popup_state::running;
        break;
    case popup_state::running:
        switch (phase) {
        case help_phase::opening_index:
            cursor.set_count(9);
            cursor = 0;
            cursor.set_wrapping(1);
            for (int index=0; index<9; ++index) {
                spawn_entry(index,position);
                if (cursor.current_value() == index)
                    select_entry(index);
                else
                    deselect_entry(index);
            }
            clear_texture_surface(&file->texture_record(1)->texture);
            phase = help_phase::selecting_page;
            [[fallthrough]];
        case help_phase::selecting_page:
            if (timer.less_than(20))
                break;
            cursor.snapshot();
            if (HELP_REPEAT(0x10))
                cursor.prev(0);
            if (HELP_REPEAT(0x20))
                cursor.next(0);
            if (cursor.changed()) {
                process_sound.request_effect(sound_effect::menu_cursor_move,0);
                for (int index=0; index<9; ++index) {
                    if (cursor.current_value() == index)
                        select_entry(index);
                    else
                        deselect_entry(index);
                }
            }
            if (HELP_PRESS(0x80001)) {
                process_sound.request_effect(sound_effect::menu_confirm,0);
            load_page:
                phase = help_phase::loading_page;
                timer = 0;
                format_notice_image(image_name,"help_%.2d.png",cursor.current_value()+1);
                process_graphics.start_background_task(load_help_image,nullptr);
                for (int index=0; index<9; ++index)
                    interrupt_entry(index);
                break;
            }
            {
                if (HELP_PRESS(0x106)) {
                    process_sound.request_effect(sound_effect::menu_cancel,0);
                    for (int index=0; index<9; ++index)
                        interrupt_entry(index);
                    state = popup_state::closing;
                    phase = help_phase::opening_index;
                    timer = 0;
                    break;
                }
                break;
            }
            break;
        case help_phase::page_loaded: {
            current_animation_pool->refresh_texture(
                file->texture_record(1),image_bytes,image_size,1,0,0);
            if (image_bytes) {
                process_allocator->release_bytes(image_bytes);
                image_bytes = nullptr;
            }
            image_bytes = nullptr;
            auto* texture = file->texture(1);
            texture->PreLoad();
            spawn_entry(13,position);
            phase = help_phase::viewing_page;
            timer = 0;
            [[fallthrough]];
        }
        case help_phase::viewing_page:
            if (timer.less_than(20))
                break;
            if (HELP_PRESS(0x20) && cursor.current_value() < 8) {
                phase = help_phase::turning_page;
                timer = 0;
                process_sound.request_effect(sound_effect::menu_confirm,0);
                cursor.next(0);
                page_transition(13,7);
                goto turn_page;
            }
            if (HELP_PRESS(0x10) && cursor.current_value() > 0) {
                phase = help_phase::turning_page;
                timer = 0;
                process_sound.request_effect(sound_effect::menu_confirm,0);
                cursor.prev(0);
                page_transition(13,8);
                goto turn_page;
            }
            if (HELP_PRESS(0x80001) || HELP_PRESS(0x106)) {
                process_sound.request_effect(sound_effect::menu_cancel,0);
                phase = help_phase::selecting_page;
                timer = 0;
                interrupt_entry(13);
                for (int index=0; index<9; ++index) {
                    spawn_entry(index,position);
                    if (cursor.current_value() == index)
                        select_entry(index);
                    else
                        deselect_entry(index);
                }
                break;
            }
            break;

        case help_phase::turning_page:
        turn_page:
            if (timer.at_least(20))
                goto load_page;
            break;
        }
        break;
    case popup_state::closing:
        if (timer.at_least(30))
            finished_flag = 1;
        break;
    }
    timer++;
    return chain_action::continue_chain;
}
#undef HELP_REPEAT
#undef HELP_PRESS
}
