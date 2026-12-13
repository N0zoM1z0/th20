#include "TitleInf.hpp"
#include "ItemResourceOwners.hpp"
#include "ProgressSaveManager.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "NativeWindowFrameClockView.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include <cstring>
#include <ctime>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern const char* name_entry_characters;
void release_scene_task_4217c0(void* task);
void __fastcall cancel_animation_handle(const AnimationHandle& handle);

std::int32_t ProgressProfile::insert_current_score() {
    auto* entry = scores[session.mode()];
    std::int32_t rank;
    for (rank = 0; rank < 10; ++rank) {
        if (entry->score <= session.current_score()) break;
        ++entry;
    }
    if (rank >= 10) return -1;
    for (std::int32_t i = 9; i > rank; --i) {
        scores[session.mode()][i] = scores[session.mode()][i - 1];
    }
    entry->score = session.current_score();
    entry->continues = session.clamped_continue_count();
    entry->stage = session.clamped_field_1f4();
    std::time(&entry->timestamp);
    strcpy_s(entry->name, sizeof(entry->name), "        ");
    entry->slowdown = native_frame_device_5c4a00->replay_slowdown();
    return rank;
}

#define SCORE_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_score_entry() {
    switch (substate) {
    case 0: {
        cursor_24.set_count(30);
        process_graphics.preload_stage_music(0, "th128_08");
        process_graphics.play_front_dialogue_voice_4d9b50(0, 17);
        if (handle_390 == 0) {
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        }
        spawn_handle(0x29);
        set_substate(1);
        stone_menu_info()->transition(2);
        stone_menu_info()->set_preview_character(player_record(0)->field_0c_value());
        spawn_handle(0x48);
        send_event(0x48, player_record(0)->field_08_value() * 4 + player_record(0)->field_0c_value() / 2 + 0x25);
        spawn_handle(session.mode() + 0x40);
        if (!handle_alive(0)) {
            spawn_handle(0);
            send_event_3(0);
        }
        auto rank = progress_save_manager_5c6108->profile(session.primary_profile_kind(),
            session.primary_character_index())->insert_current_score();
        { session.set_stage(0); }
        if (rank >= 0) {
            mode_timer = 0;
            cursor_24.set_wrapping(1);
            cursor_24 = rank;
            name_cursor = 0;
            name_cursor.set_count(std::strlen(name_entry_characters));
            name_cursor.set_wrapping(1);
            strcpy_s(replay_name, sizeof(replay_name), progress_save_manager_5c6108->metadata().name);
            if (std::strcmp(replay_name, "        ") != 0) name_cursor.prev();
            std::int32_t length = 8;
            for (; length > 0; --length) {
                if (replay_name[length - 1] != ' ') break;
            }
            replay_name_length = length;
            name_entered = 0;
        } else {
            cursor_24 = -1;
            name_entered = 1;
        }
        [[fallthrough]];
    }
    case 1:
        if (mode_timer.greater_than(6)) set_substate(2);
        break;
    case 2:
        if (!name_entered) {
            name_cursor.snapshot();
            if (SCORE_INPUT(repeated_or_pressed, 0x10)) name_cursor -= 13;
            if (SCORE_INPUT(repeated_or_pressed, 0x20)) name_cursor += 13;
            if (SCORE_INPUT(repeated_or_pressed, 0x40)) {
                if (name_cursor.current_value() % 13 != 0) name_cursor.prev();
                else name_cursor += 12;
            }
            if (SCORE_INPUT(repeated_or_pressed, 0x80)) {
                if (name_cursor.current_value() % 13 != 12) name_cursor.next();
                else name_cursor -= 12;
            }
            if (name_cursor.changed()) process_sound.request_effect(10, 0);
        }
        if (SCORE_INPUT(pressed_bits, 0x80001)) {
            if (!name_entered) {
                const auto length = std::strlen(name_entry_characters);
                if (name_cursor.less_than(length - 3)) {
                    if (replay_name_length < 8) {
                        const char character = name_entry_characters[name_cursor.current_value()];
                        replay_name[replay_name_length] = character;
                        ++replay_name_length;
                        if (replay_name_length >= 8) name_cursor = length - 1;
                    } else {
                        const char character = name_entry_characters[name_cursor.current_value()];
                        replay_name[replay_name_length - 1] = character;
                    }
                } else if (name_cursor.selected(length - 3)) {
                    if (replay_name_length < 8) {
                        replay_name[replay_name_length] = ' ';
                        ++replay_name_length;
                        if (replay_name_length >= 8) name_cursor = length - 1;
                    } else {
                        replay_name[replay_name_length - 1] = ' ';
                    }
                } else if (name_cursor.selected(length - 2)) {
                    if (!replay_name_length) break;
                    --replay_name_length;
                    replay_name[replay_name_length] = ' ';
                } else if (name_cursor.selected(length - 1)) {
                    strcpy_s(progress_save_manager_5c6108->primary_profile()->scores[session.mode()][cursor_24.current_value()].name,
                        sizeof(replay_name), replay_name);
                    strcpy_s(progress_save_manager_5c6108->metadata().name, sizeof(replay_name), replay_name);
                    set_substate(3);
                }
                process_sound.request_effect(7, 0);
            } else {
                set_substate(3);
                process_sound.request_effect(7, 0);
            }
        }
        if (SCORE_INPUT(pressed_bits, 0x106)) {
            if (!name_entered) {
                if (replay_name_length != 0) {
                    process_sound.request_effect(9, 0);
                    --replay_name_length;
                    replay_name[replay_name_length] = ' ';
                }
            } else {
                set_substate(3);
                process_sound.request_effect(7, 0);
            }
        }
        break;
    case 3:
        if (mode_timer.at_least(6)) {
            stone_menu_info()->close();
            interrupt_and_clear_handle(0x29);
            interrupt_and_clear_handle(session.primary_profile_kind_forward() + 0x3c);
            interrupt_and_clear_handle(session.mode() + 0x40);
            interrupt_and_clear_handle(0x48);
            if (session.clamped_continue_count() == 0) {
                set_mode(16);
            } else {
                release_scene_task_4217c0(current_replay_record);
                cancel_animation_handle(handle_390);
                handle_390 = 0;
                cursor_24.restore();
                set_mode(1);
                process_graphics.preload_stage_music(0, "th20_01");
                process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
            }
        }
    }
    return 1;
}

namespace th20 {
#undef SCORE_INPUT
} // namespace th20
