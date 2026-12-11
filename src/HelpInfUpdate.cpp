#include "HelpInf.hpp"
#include "AnimationFile.hpp"
#include "NativeRendererTextureMemoryView.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "SoundInf.hpp"
#include "DiagnosticAllocator.hpp"
#include <d3d9.h>

namespace th20 {
extern InputButtonState* process_input_views[4];
void __fastcall clear_texture_surface_449d80(IDirect3DTexture9** texture_slot);
void format_notice_image(char*, const char*, ...);
void load_help_image(void*);

#define HELP_REPEAT(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->repeated_or_pressed(mask) : 0)
#define HELP_PRESS(mask) (!(((2 & 1) == 1) || !process_input_views[2]) ? process_input_views[2]->pressed_bits(mask) : 0)

std::int32_t HelpInf::update() {
    Vector3 position(image_x,0.0f,0.0f);
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        switch (phase) {
        case 0:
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
            clear_texture_surface_449d80(&file->texture_record(1)->texture);
            phase = 1;
            [[fallthrough]];
        case 1:
            if (timer.less_than(20))
                break;
            cursor.snapshot();
            if (HELP_REPEAT(0x10))
                cursor.prev(0);
            if (HELP_REPEAT(0x20))
                cursor.next(0);
            if (cursor.changed()) {
                process_sound.request_effect(10,0);
                for (int index=0; index<9; ++index) {
                    if (cursor.current_value() == index)
                        select_entry(index);
                    else
                        deselect_entry(index);
                }
            }
            if (HELP_PRESS(0x80001)) {
                process_sound.request_effect(7,0);
            load_page:
                phase = 2;
                timer = 0;
                format_notice_image(image_name,"help_%.2d.png",cursor.current_value()+1);
                process_graphics.start_background_task(load_help_image,nullptr);
                for (int index=0; index<9; ++index)
                    interrupt_entry(index);
                break;
            }
            {
                if (HELP_PRESS(0x106)) {
                    process_sound.request_effect(9,0);
                    for (int index=0; index<9; ++index)
                        interrupt_entry(index);
                    state = 2;
                    phase = 0;
                    timer = 0;
                    break;
                }
                break;
            }
            break;
        case 3: {
            reinterpret_cast<NativeRendererTextureMemoryView*>(current_animation_pool)->refresh_texture(
                file->texture_record(1),image_bytes,image_size,1,0,0);
            if (image_bytes) {
                process_allocator->release_bytes(image_bytes);
                image_bytes = nullptr;
            }
            image_bytes = nullptr;
            auto* texture = file->texture(1);
            texture->PreLoad();
            spawn_entry(13,position);
            phase = 4;
            timer = 0;
            [[fallthrough]];
        }
        case 4:
            if (timer.less_than(20))
                break;
            if (HELP_PRESS(0x20) && cursor.current_value() < 8) {
                phase = 5;
                timer = 0;
                process_sound.request_effect(7,0);
                cursor.next(0);
                page_transition(13,7);
                goto turn_page;
            }
            if (HELP_PRESS(0x10) && cursor.current_value() > 0) {
                phase = 5;
                timer = 0;
                process_sound.request_effect(7,0);
                cursor.prev(0);
                page_transition(13,8);
                goto turn_page;
            }
            if (HELP_PRESS(0x80001) || HELP_PRESS(0x106)) {
                process_sound.request_effect(9,0);
                phase = 1;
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

        case 5:
        turn_page:
            if (timer.at_least(20))
                goto load_page;
            break;
        }
        break;
    case 2:
        if (timer.at_least(30))
            finished_flag = 1;
        break;
    }
    timer++;
    return 1;
}
#undef HELP_REPEAT
#undef HELP_PRESS
}
