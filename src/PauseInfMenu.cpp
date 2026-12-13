#include "PauseInf.hpp"

#include "AnimationFile.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "ClockScalar.hpp"
#include "DialogueText.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HelpInf.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"
#include "NativeAnimationChildHandleLookup.hpp"
#include "NativeCardFinishViews.hpp"
#include "OptionTaskInf.hpp"
#include "PauseAnimationEvents.hpp"
#include "Player.hpp"
#include "ProgressSaveManager.hpp"
#include "ReplayRecords.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"

#include <d3dx9math.h>
#include <cstdio>
#include <cstring>

namespace th20 {

extern InputButtonState* process_input_views[4];
extern const char* name_entry_characters;
extern std::uint32_t native_loading_flag_5b8858;
void release_scene_task_4217c0(void* task);
TaskInfo* front_task();

#define PAUSE_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

// Keep the cursor dispatch and its shared exits in the owning switch.
} // namespace th20

using namespace th20;

void PauseInf::update_menu() {
    switch (substate) {
    case 0:
        if (substate_timer.at_least(10)) {
            {
                change_substate(6);
                menu_cursor.set_count(6);
            }
            if (current_game_controller->restart()) {
                menu_cursor.exclude(2u);
                menu_cursor.exclude(3u);
            }
            if (session.clamped_continue_count() > 0) {
                {
                    menu_cursor.exclude(2u);
                    menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
                }
                pause_child_event5(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x79, 0));
                pause_child_event5(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7f, 0));
                pause_child_event5(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x8a, 0));
            }
            menu_cursor.set_wrapping(1);
            menu_cursor = 0;
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            field_e8 = 0;
        }
        break;
    case 1:
        if (substate_timer.at_least(10)) {
            change_substate(6);
            menu_cursor.set_count(6);
            menu_cursor.exclude(3u);
            menu_cursor.exclude(2u);
            menu_cursor.exclude(0u);
            menu_cursor.exclude(4u);
            menu_cursor.set_wrapping(1);
            menu_cursor = 1;
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            field_e8 = 1;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (substate_timer.at_least(10)) {
            {
                current_front->snapshot_score();
                prepare_name_entry();
            }
            if (field_e4 == 0) {
                change_substate(15);
                menu_animation.clear_flag0_recursively();
            } else {
            show_result:
                {
                    change_substate(6);
                    menu_cursor.set_count(6);
                    menu_cursor.set_wrapping(1);
                }
                if (!pause_flags.practice && !session.field_70_nonzero()) {
                    menu_animation = front_file->spawn_flag4("front", 0x93, nullptr);
                    if (session.clamped_continue_count() > 0) {
                        menu_cursor.exclude(2u);
                    }
                    if (session.result_counter() <= 0) {
                        menu_cursor.exclude(0u);
                        menu_cursor = 1;
                    } else {
                        menu_cursor = 0;
                    }
                } else {
                    {
                        menu_animation = front_file->spawn_flag4("front", 0x94, nullptr);
                        menu_cursor.exclude(0u);
                        menu_cursor.exclude(3u);
                        menu_cursor = 0;
                    }
                    if (!pause_flags.practice) {
                        menu_cursor = 5;
                    }
                }
                pause_menu_event3(menu_animation);
                menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            }
        }
        break;
    case 6:
        if (substate_timer.at_most(1) && mode == 2 && session.result_counter() <= 0) {
            menu_cursor.exclude(0u);
        }
        menu_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, 0x10)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x20)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            process_sound.request_effect(10, 0);
        }
        if (PAUSE_INPUT(pressed_bits, 0x80001)) {
            {
                process_sound.request_effect(7, 0);
            }
            switch (menu_cursor.current_value()) {
            case 0:
                cancel_animation_handle(secondary_animation);
                cancel_animation_handle(menu_animation);
                change_substate(18);
                break;
            case 1:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x78, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7e, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x84, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x87, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x89, 0));
                if (!current_game_controller->restart() && mode == 1) {
                    change_substate(7);
                } else {
                    change_substate(18);
                }
                break;
            case 2:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x79, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7f, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x8a, 0));
                if (mode == 1) {
                    change_substate(9);
                } else {
                    change_substate(10);
                }
                break;
            case 3:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7a, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x80, 0));
                change_substate(14);
                break;
            case 4:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7b, 0));
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x81, 0));
                change_substate(16);
                break;
            case 5:
                goto select_quit;
            }
            substate_timer = 0;
        }
        if (field_e8 == 0) {
            if (PAUSE_INPUT(pressed_bits, 0x200000) && !menu_cursor.is_excluded(5)) {
            select_quit:
                { process_sound.request_effect(7, 0); }
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x7c, 0));
                { menu_cursor = 5; }
                if (!current_game_controller->restart() && mode == 1) {
                    change_substate(7);
                } else {
                    secondary_animation.retire();
                    change_substate(18);
                }
                break;
            }
            if (PAUSE_INPUT(pressed_bits, 0x100)) {
            resume_play:
                cancel_animation_handle(secondary_animation);
                cancel_animation_handle(menu_animation);
                menu_cursor = 0;
                change_substate(18);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, 0x10000)) {
            { process_sound.request_effect(7, 0); }
            pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                   .find_child_handle_44c7b0(0x78, 0));
            menu_cursor = 1;
            change_substate(18);
        }
        break;
    case 7:
    case 9:
        if (substate_timer.less_than(20)) {
            break;
        } else if (substate_timer.equals(20)) {
            menu_cursor.save();
            menu_cursor.set_count(2);
            menu_cursor.set_wrapping(1);
            menu_cursor = 1;
            menu_animation.interrupt(14);
        }
        if (substate_timer.less_than(30)) {
            break;
        } else if (substate_timer.equals(30)) {
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 15));
        }
        menu_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, 0x10)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x20)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 15));
            process_sound.request_effect(10, 0);
        }
        if (PAUSE_INPUT(pressed_bits, 0x80001)) {
            switch (menu_cursor.current_value()) {
            case 0:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x8e, 0));
                if (substate == 9) {
                    change_substate(10);
                } else {
                    change_substate(8);
                }
                process_sound.request_effect(7, 0);
                break;
            case 1:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x8f, 0));
                change_substate(8);
                process_sound.request_effect(9, 0);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, 0x106)) {
            { process_sound.request_effect(9, 0); }
            switch (menu_cursor.current_value()) {
            case 0:
                menu_cursor = 1;
                menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 15));
                break;
            case 1:
                pause_child_event6(reinterpret_cast<NativeAnimationHandleForwardView&>(menu_animation)
                                       .find_child_handle_44c7b0(0x8f, 0));
                change_substate(8);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, 0x100) && mode == 1) {
            goto resume_play;
        }
        break;
    case 8:
        if (substate_timer.at_least(20)) {
            switch (menu_cursor.current_value()) {
            case 0:
                cancel_animation_handle(menu_animation);
                menu_cursor.restore();
                change_substate(18);
                break;
            case 1:
                { menu_cursor.restore(); }
                if (session.clamped_continue_count() > 0) {
                    menu_cursor.exclude(2u);
                }
                menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
                change_substate(6);
                break;
            }
        }
        break;
    case 10:
        if (substate_timer.at_least(20)) {
            pause_flags.mode = 1;
            change_substate(11);
            menu_animation.clear_flag0_recursively();
            menu_cursor.save();
            menu_cursor.set_count(25);
            menu_cursor.set_wrapping(1);
            menu_cursor = 0;
            for (int slot = 1; slot <= 25; ++slot) {
                char filename[64];
                sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", slot);
                replay_tasks[slot - 1] = load_replay(filename);
            }
        }
        break;
    case 12:
    case 15:
        if (substate_timer.less_than(10)) {
            break;
        }
        name_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, 0x10)) {
            name_cursor -= 13;
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x20)) {
            name_cursor += 13;
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x40)) {
            if (name_cursor.current_value() % 13 != 0) {
                name_cursor.prev();
            } else {
                name_cursor += 12;
            }
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x80)) {
            if (name_cursor.current_value() % 13 != 12) {
                name_cursor.next();
            } else {
                name_cursor -= 12;
            }
        }
        if (name_cursor.changed()) {
            process_sound.request_effect(10, 0);
        }
        if (PAUSE_INPUT(pressed_bits, 0x80001)) {
            const auto alphabet_length = std::strlen(name_entry_characters);
            if (name_cursor.less_than(alphabet_length - 3)) {
                if (name_length < 8) {
                    const char character = name_entry_characters[name_cursor.current_value()];
                    replay_name[name_length] = character;
                    ++name_length;
                    if (name_length >= 8) {
                        name_cursor = alphabet_length - 1;
                    }
                } else {
                    const char character = name_entry_characters[name_cursor.current_value()];
                    replay_name[name_length - 1] = character;
                }
            } else if (name_cursor.selected(alphabet_length - 3)) {
                if (name_length < 8) {
                    replay_name[name_length] = ' ';
                    ++name_length;
                    if (name_length >= 8) {
                        name_cursor = alphabet_length - 1;
                    }
                } else {
                    replay_name[name_length - 1] = ' ';
                }
            } else if (name_cursor.selected(alphabet_length - 2)) {
                if (name_length == 0) {
                    break;
                }
                --name_length;
                replay_name[name_length] = ' ';
                process_sound.request_effect(9, 0);
                break;
            } else if (name_cursor.selected(alphabet_length - 1)) {
                if (substate == 12) {
                    pause_flags.mode = 1;
                    process_sound.request_effect(17, 0);
                    char filename[64];
                    sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", menu_cursor.current_value() + 1);
                    release_scene_task_4217c0(replay_tasks[menu_cursor.current_value()]);
                    current_replay_record->save(filename, replay_name, 0, 1);
                    replay_tasks[menu_cursor.current_value()] = load_replay(filename);
                    change_substate(11);
                    strcpy_s(progress_save_manager_5c6108->metadata().name, 10, replay_name);
                } else {
                    process_sound.request_effect(7, 0);
                    auto& scores = progress_save_manager_5c6108->primary_profile()->scores[session.mode()];
                    const auto offset = menu_cursor.current_value() * sizeof(ProgressScore);
                    strcpy_s(reinterpret_cast<char*>(&scores) + offset + offsetof(ProgressScore, name), 10, replay_name);
                    strcpy_s(progress_save_manager_5c6108->metadata().name, 10, replay_name);
                    goto show_result;
                }
            }
            process_sound.request_effect(7, 0);
            break;
        }
        if (PAUSE_INPUT(pressed_bits, 0x106)) {
            process_sound.request_effect(9, 0);
            if (name_length == 0) {
                if (substate == 12) {
                    pause_flags.mode = 1;
                    change_substate(11);
                }
            } else {
                --name_length;
                replay_name[name_length] = ' ';
            }
        }
        break;
    case 11:
        if (substate_timer.less_than(10)) {
            break;
        }
        menu_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, 0x10)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, 0x20)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            process_sound.request_effect(10, 0);
        }
        if (PAUSE_INPUT(pressed_bits, 0x80001)) {
            pause_flags.mode = 2;
            change_substate(12);
            name_cursor = 0;
            name_cursor.set_count(std::strlen(name_entry_characters));
            name_cursor.set_wrapping(1);
            if (!field_e0 || session.field_70_nonzero()) {
                current_replay_record->capture_session(0);
            } else {
                current_replay_record->capture_session(1);
            }
            strcpy_s(replay_name, 9, progress_save_manager_5c6108->metadata().name);
            name_length = 0;
            if (std::strcmp(replay_name, "        ") != 0) {
                name_cursor.prev();
            }
            int length;
            for (length = 8; length > 0; --length) {
                if (replay_name[length - 1] != ' ') {
                    break;
                }
            }
            name_length = length;
            process_sound.request_effect(7, 0);
            break;
        }
        if (PAUSE_INPUT(pressed_bits, 0x106)) {
            pause_flags.mode = 0;
            menu_cursor.restore();
            menu_cursor.set_count(6);
            menu_cursor.set_wrapping(1);
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            for (int slot = 0; slot < 25; ++slot) {
                release_scene_task_4217c0(replay_tasks[slot]);
                replay_tasks[slot] = nullptr;
            }
            if (mode == 1) {
                change_substate(18);
                menu_cursor = 1;
            } else {
                change_substate(6);
                set_animation_handle_flag0_recursively(&menu_animation);
                if (session.field_70_nonzero()) {
                    menu_cursor.exclude(0u);
                    menu_cursor.exclude(3u);
                }
            }
            process_sound.request_effect(9, 0);
        }
        break;
    case 14:
        if (substate_timer.equals(20)) {
            menu_animation.clear_flag0_recursively();
            create_help_task();
            current_help->set_image_x(32.0f);
        }
        if (current_help && current_help->finished()) {
            release_scene_task_4217c0(current_help);
            change_substate(6);
            set_animation_handle_flag0_recursively(&menu_animation);
        }
        break;
    case 16:
        if (substate_timer.equals(20)) {
            { menu_animation.clear_flag0_recursively(); }
            // The SDK type keeps the position in the native stack buffer region.
            static_assert(sizeof(D3DXVECTOR3) == sizeof(Vector3));
            static_assert(alignof(D3DXVECTOR3) == alignof(Vector3));
            D3DXVECTOR3 position(52.0f, 76.0f, 0.0f);
            create_option_task(reinterpret_cast<const Vector3*>(&position));
            current_option->set_field_9c(1);
        }
        if (substate_timer.greater_than(20) && !current_option) {
            change_substate(6);
            set_animation_handle_flag0_recursively(&menu_animation);
        }
        break;
    case 18:
        if (substate_timer.at_least(12)) {
            if (mode == 1) {
                finish_pause();
            } else if (mode == 2) {
                finish_result();
            } else if (mode == 3) {
                finish_result();
            }
            switch (menu_cursor.current_value()) {
            case 0:
                if (mode == 1) {
                    process_sound.resume_channels();
                    process_sound.queue_resume_music();
                } else if (mode == 2) {
                    if (field_e0) {
                        process_graphics.set_next_scene_4be250(10);
                    } else if (session.clamped_field_1f4() == 7) {
                        process_graphics.set_next_scene_4be250(14);
                    } else {
                        {
                            player_record(0)->set_field_b8(2);
                            player_record(0)->set_field_c0(0);
                            player_record(0)->set_field_cc_clamped(3);
                            player_record(0)->set_field_d0(0);
                            player_record(0)->set_field_30(0);
                            player_record(0)->add_field_30_and_check(player_record(0)->starting_power() * 4);
                            player(0)->rebuild_option_animations(-1);
                            static_cast<FrontInf*>(front_task())->update_progress_handles_50(
                                player_record(0)->clamped_field_b8(), player_record(0)->clamped_field_c0(),
                                player_record(0)->clamped_field_bc());
                            static_cast<FrontInf*>(front_task())->update_progress_handles_6c(
                                player_record(0)->clamped_field_cc(), player_record(0)->clamped_field_d0(),
                                player_record(0)->clamped_field_d8());
                            session.increment_continue_count();
                            session.set_result_counter(session.result_counter() - 1);
                            session.set_primary_score(0);
                        }
                        current_game_controller->game_flags.bits &= ~0x10u;
                        process_sound.resume_channels();
                        process_sound.enqueue(2, -1, saved_music_name);
                        while (process_sound.poll()) {}
                        { process_sound.seek_music(saved_music_time); }
                        { default_timer_clock.set(saved_game_speed); }
                        if (current_front->has_dialogue()) {
                            current_front->dialogue_value()->resume_animation();
                        }
                        current_front->resume_animation();
                        native_loading_flag_5b8858 = saved_loading_flag;
                    }
                }
                break;
            case 1:
                process_graphics.surface_animation_file()->spawn("text", 3, -1, nullptr);
                {
                    secondary_animation.retire();
                    menu_animation.retire();
                    process_graphics.request_scene(4);
                }
                if (session.clamped_field_1f4() >= 4 && session.clamped_field_1f4() <= 6 &&
                    mode == 2 && !session.field_70_nonzero() && !current_game_controller->restart()) {
                    const auto shot = player_record(0)->field_0c_value();
                    if (progress_save_manager_5c6108->continue_statistic(shot) < 9) {
                        const auto flag = player_record(0)->field_0c_value() + 1;
                        progress_save_manager_5c6108->mark_continue_flag(flag);
                        const auto index = player_record(0)->field_0c_value();
                        progress_save_manager_5c6108->increment_continue_statistic(index);
                    }
                }
                break;
            case 5:
                process_graphics.surface_animation_file()->spawn("text", 3, -1, nullptr);
                {
                    secondary_animation.retire();
                    menu_animation.retire();
                }
                if (current_game_controller->restart()) {
                    process_graphics.set_next_scene_4be250(11);
                } else if (session.field_70_nonzero()) {
                    process_graphics.set_next_scene_4be250(10);
                } else if (session.mode() == 4) {
                    process_graphics.set_next_scene_4be250(10);
                } else {
                    process_graphics.set_next_scene_4be250(24);
                }
                break;
            }
            change_mode(0);
        }
        break;
    }
}

namespace th20 {

#undef PAUSE_INPUT

} // namespace th20
