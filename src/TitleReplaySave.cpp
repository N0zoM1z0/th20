#include "TitleInf.hpp"

#include "Graphics.hpp"
#include "InputState.hpp"
#include "ProgressSaveManager.hpp"
#include "SoundInf.hpp"

#include <cstdio>
#include <cstring>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern const char* name_entry_characters;
void release_scene_task_4217c0(void* task);
void __fastcall cancel_animation_handle(const AnimationHandle& handle);

#define TITLE_REPLAY_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_replay_save() {
    switch (substate) {
    case 0:
        cursor_24.set_count(25);
        cursor_24.set_wrapping(1);
        cursor_24 = 0;
        session.set_stage(8);
        for (int slot = 1; slot <= 25; ++slot) {
            char filename[64];
            sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", slot);
            replay_records[slot - 1] = load_replay(filename);
        }
        if (!handle_alive(0)) {
            spawn_handle(0);
            send_event_3(0);
        }
        spawn_handle(42);
        set_substate(1);
        [[fallthrough]];
    case 1:
        if (mode_timer.greater_than(6)) {
            set_substate(2);
        }
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x10)) cursor_24.prev();
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x20)) cursor_24.next();
        if (cursor_24.changed()) process_sound.request_effect(10, 0);
        if (TITLE_REPLAY_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            break;
        }
        if (TITLE_REPLAY_INPUT(pressed_bits, 0x80001)) {
            replay_slot = cursor_24.current_value();
            name_cursor = 0;
            name_cursor.set_count(std::strlen(name_entry_characters));
            name_cursor.set_wrapping(1);
            current_replay_record->capture_session(1);
            strcpy_s(replay_name, sizeof(replay_name), progress_save_manager_5c6108->metadata().name);
            replay_name_length = 0;
            if (std::strcmp(replay_name, "        ") != 0) {
                name_cursor.prev();
            }
            int length;
            for (length = 8; length > 0; --length) {
                if (replay_name[length - 1] != ' ') break;
            }
            replay_name_length = length;
            process_sound.request_effect(7, 0);
            set_substate(3);
        }
        break;
    case 3:
        name_cursor.snapshot();
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x10)) name_cursor -= 13;
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x20)) name_cursor += 13;
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x40)) {
            if (name_cursor.current_value() % 13 != 0) {
                name_cursor.prev();
            } else {
                name_cursor += 12;
            }
        }
        if (TITLE_REPLAY_INPUT(repeated_or_pressed, 0x80)) {
            if (name_cursor.current_value() % 13 != 12) {
                name_cursor.next();
            } else {
                name_cursor -= 12;
            }
        }
        if (name_cursor.changed()) process_sound.request_effect(10, 0);
        if (TITLE_REPLAY_INPUT(pressed_bits, 0x80001)) {
            const auto alphabet_length = std::strlen(name_entry_characters);
            if (name_cursor.less_than(alphabet_length - 3)) {
                if (replay_name_length < 8) {
                    const char character = name_entry_characters[name_cursor.current_value()];
                    replay_name[replay_name_length] = character;
                    ++replay_name_length;
                    if (replay_name_length >= 8) name_cursor = alphabet_length - 1;
                } else {
                    const char character = name_entry_characters[name_cursor.current_value()];
                    replay_name[replay_name_length - 1] = character;
                }
            } else if (name_cursor.selected(alphabet_length - 3)) {
                if (replay_name_length < 8) {
                    replay_name[replay_name_length] = ' ';
                    ++replay_name_length;
                    if (replay_name_length >= 8) name_cursor = alphabet_length - 1;
                } else {
                    replay_name[replay_name_length - 1] = ' ';
                }
            } else if (name_cursor.selected(alphabet_length - 2)) {
                if (replay_name_length == 0) break;
                --replay_name_length;
                replay_name[replay_name_length] = ' ';
            } else if (name_cursor.selected(alphabet_length - 1)) {
                process_sound.request_effect(17, 0);
                char filename[64];
                sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", cursor_24.current_value() + 1);
                release_scene_task_4217c0(replay_records[cursor_24.current_value()]);
                current_replay_record->save(filename, replay_name, 1, 0);
                replay_records[cursor_24.current_value()] = load_replay(filename);
                strcpy_s(progress_save_manager_5c6108->metadata().name, sizeof(replay_name), replay_name);
                set_substate(2);
            }
            process_sound.request_effect(7, 0);
        }
        if (TITLE_REPLAY_INPUT(pressed_bits, 0x106)) {
            if (replay_name_length != 0) {
                process_sound.request_effect(9, 0);
                --replay_name_length;
                replay_name[replay_name_length] = ' ';
            } else {
                set_substate(2);
            }
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(42);
            cancel_animation_handle(handle_390);
            handle_390 = 0;
            set_mode(1);
            cursor_24.restore();
            release_scene_task_4217c0(current_replay_record);
            process_graphics.preload_stage_music(0, "th20_01");
            process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
            for (int slot = 0; slot < 25; ++slot) {
                release_scene_task_4217c0(replay_records[slot]);
            }
            replay_records.fill(nullptr);
        }
        break;
    }
    return 1;
}

namespace th20 {

#undef TITLE_REPLAY_INPUT
} // namespace th20
