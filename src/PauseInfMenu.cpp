#include "EclProtocol.hpp"
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "WindowState.hpp"

#include "AnimationFile.hpp"
#include "AnimationHandleEnableDrawing.hpp"
#include "ClockScalar.hpp"
#include "DialogueText.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "HelpInf.hpp"
#include "HudGauge.hpp"
#include "InputState.hpp"
#include "Animation.hpp"
#include "AnimationHandle.hpp"
#include "CardFinish.hpp"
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
void release_scene_task(void* task);
TaskInf* front_task();

#define PAUSE_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

void PauseInf::update_menu() {
    switch (substate) {
    case pause_menu_state::pause_opening:
        if (substate_timer.at_least(10)) {
            {
                change_substate(pause_menu_state::selecting);
                menu_cursor.set_count(6);
            }
            if (current_game_controller->replay_mode_value()) {
                menu_cursor.exclude(2u);
                menu_cursor.exclude(3u);
            }
            if (session.clamped_continue_count() > 0) {
                {
                    menu_cursor.exclude(2u);
                    menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
                }
                pause_child_event5(menu_animation
                                       .resolve_child_handle(0x79, 0));
                pause_child_event5(menu_animation
                                       .resolve_child_handle(0x7f, 0));
                pause_child_event5(menu_animation
                                       .resolve_child_handle(0x8a, 0));
            }
            menu_cursor.set_wrapping(1);
            menu_cursor = 0;
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            replay_end_menu = 0;
        }
        break;
    case pause_menu_state::replay_end_opening:
        if (substate_timer.at_least(10)) {
            change_substate(pause_menu_state::selecting);
            menu_cursor.set_count(6);
            menu_cursor.exclude(3u);
            menu_cursor.exclude(2u);
            menu_cursor.exclude(0u);
            menu_cursor.exclude(4u);
            menu_cursor.set_wrapping(1);
            menu_cursor = 1;
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            replay_end_menu = 1;
        }
        break;
    case pause_menu_state::game_over_opening:
    case pause_menu_state::clear_result_opening:
    case pause_menu_state::result_opening:
    case pause_menu_state::spell_practice_result_opening:
        if (substate_timer.at_least(10)) {
            {
                current_front->snapshot_score();
                prepare_name_entry();
            }
            if (skip_name_entry == 0) {
                change_substate(pause_menu_state::score_name_entry);
                menu_animation.disable_drawing_recursively();
            } else {
            show_result:
                {
                    change_substate(pause_menu_state::selecting);
                    menu_cursor.set_count(6);
                    menu_cursor.set_wrapping(1);
                }
                if (!pause_flags.practice && !session.is_practice()) {
                    menu_animation = front_file->spawn_secondary("front", 0x93, nullptr);
                    if (session.clamped_continue_count() > 0) {
                        menu_cursor.exclude(2u);
                    }
                    if (session.credits_value() <= 0) {
                        menu_cursor.exclude(0u);
                        menu_cursor = 1;
                    } else {
                        menu_cursor = 0;
                    }
                } else {
                    {
                        menu_animation = front_file->spawn_secondary("front", 0x94, nullptr);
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
    case pause_menu_state::selecting:
        if (substate_timer.at_most(1) && mode == pause_mode::game_over && session.credits_value() <= 0) {
            menu_cursor.exclude(0u);
        }
        menu_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, input_button::up)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::down)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        }
        if (PAUSE_INPUT(pressed_bits, input_button::confirm)) {
            {
                process_sound.request_effect(sound_effect::menu_confirm, 0);
            }
            switch (menu_cursor.current_value()) {
            case pause_menu_entry::resume:
                cancel_animation_handle(secondary_animation);
                cancel_animation_handle(menu_animation);
                change_substate(pause_menu_state::closing);
                break;
            case pause_menu_entry::quit_to_title:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x78, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x7e, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x84, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x87, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x89, 0));
                if (!current_game_controller->replay_mode_value() && mode == pause_mode::paused) {
                    change_substate(pause_menu_state::confirm_leave);
                } else {
                    change_substate(pause_menu_state::closing);
                }
                break;
            case pause_menu_entry::save_replay:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x79, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x7f, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x8a, 0));
                if (mode == pause_mode::paused) {
                    change_substate(pause_menu_state::confirm_save_replay);
                } else {
                    change_substate(pause_menu_state::replay_slots_loading);
                }
                break;
            case pause_menu_entry::manual:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x7a, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x80, 0));
                change_substate(pause_menu_state::manual);
                break;
            case pause_menu_entry::options:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x7b, 0));
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x81, 0));
                change_substate(pause_menu_state::options);
                break;
            case pause_menu_entry::retry:
                goto select_quit;
            }
            substate_timer = 0;
        }
        if (replay_end_menu == 0) {
            if (PAUSE_INPUT(pressed_bits, input_button::retry_shortcut) && !menu_cursor.is_excluded(5)) {
            select_quit:
                { process_sound.request_effect(sound_effect::menu_confirm, 0); }
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x7c, 0));
                { menu_cursor = 5; }
                if (!current_game_controller->replay_mode_value() && mode == pause_mode::paused) {
                    change_substate(pause_menu_state::confirm_leave);
                } else {
                    secondary_animation.retire();
                    change_substate(pause_menu_state::closing);
                }
                break;
            }
            if (PAUSE_INPUT(pressed_bits, input_button::pause)) {
            resume_play:
                cancel_animation_handle(secondary_animation);
                cancel_animation_handle(menu_animation);
                menu_cursor = 0;
                change_substate(pause_menu_state::closing);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, input_button::quit_shortcut)) {
            { process_sound.request_effect(sound_effect::menu_confirm, 0); }
            pause_child_event6(menu_animation
                                   .resolve_child_handle(0x78, 0));
            menu_cursor = 1;
            change_substate(pause_menu_state::closing);
        }
        break;
    case pause_menu_state::confirm_leave:
    case pause_menu_state::confirm_save_replay:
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
        if (PAUSE_INPUT(repeated_or_pressed, input_button::up)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::down)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 15));
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        }
        if (PAUSE_INPUT(pressed_bits, input_button::confirm)) {
            switch (menu_cursor.current_value()) {
            case confirm_choice::yes:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x8e, 0));
                if (substate == pause_menu_state::confirm_save_replay) {
                    change_substate(pause_menu_state::replay_slots_loading);
                } else {
                    change_substate(pause_menu_state::confirm_closing);
                }
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                break;
            case confirm_choice::no:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x8f, 0));
                change_substate(pause_menu_state::confirm_closing);
                process_sound.request_effect(sound_effect::menu_cancel, 0);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, input_button::cancel)) {
            { process_sound.request_effect(sound_effect::menu_cancel, 0); }
            switch (menu_cursor.current_value()) {
            case confirm_choice::yes:
                menu_cursor = 1;
                menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 15));
                break;
            case confirm_choice::no:
                pause_child_event6(menu_animation
                                       .resolve_child_handle(0x8f, 0));
                change_substate(pause_menu_state::confirm_closing);
                break;
            }
        }
        if (PAUSE_INPUT(pressed_bits, input_button::pause) && mode == pause_mode::paused) {
            goto resume_play;
        }
        break;
    case pause_menu_state::confirm_closing:
        if (substate_timer.at_least(20)) {
            switch (menu_cursor.current_value()) {
            case confirm_choice::yes:
                cancel_animation_handle(menu_animation);
                menu_cursor.restore();
                change_substate(pause_menu_state::closing);
                break;
            case confirm_choice::no:
                { menu_cursor.restore(); }
                if (session.clamped_continue_count() > 0) {
                    menu_cursor.exclude(2u);
                }
                menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
                change_substate(pause_menu_state::selecting);
                break;
            }
        }
        break;
    case pause_menu_state::replay_slots_loading:
        if (substate_timer.at_least(20)) {
            pause_flags.mode = pause_replay_view::slot_list;
            change_substate(pause_menu_state::replay_slot_select);
            menu_animation.disable_drawing_recursively();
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
    case pause_menu_state::replay_name_entry:
    case pause_menu_state::score_name_entry:
        if (substate_timer.less_than(10)) {
            break;
        }
        name_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, input_button::up)) {
            name_cursor -= 13;
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::down)) {
            name_cursor += 13;
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::left)) {
            if (name_cursor.current_value() % 13 != 0) {
                name_cursor.prev();
            } else {
                name_cursor += 12;
            }
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::right)) {
            if (name_cursor.current_value() % 13 != 12) {
                name_cursor.next();
            } else {
                name_cursor -= 12;
            }
        }
        if (name_cursor.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        }
        if (PAUSE_INPUT(pressed_bits, input_button::confirm)) {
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
                process_sound.request_effect(sound_effect::menu_cancel, 0);
                break;
            } else if (name_cursor.selected(alphabet_length - 1)) {
                if (substate == pause_menu_state::replay_name_entry) {
                    pause_flags.mode = pause_replay_view::slot_list;
                    process_sound.request_effect(sound_effect::extend, 0);
                    char filename[64];
                    sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", menu_cursor.current_value() + 1);
                    release_scene_task(replay_tasks[menu_cursor.current_value()]);
                    current_replay_record->save(filename, replay_name, 0, 1);
                    replay_tasks[menu_cursor.current_value()] = load_replay(filename);
                    change_substate(pause_menu_state::replay_slot_select);
                    strcpy_s(progress_save_manager->metadata().name, 10, replay_name);
                } else {
                    process_sound.request_effect(sound_effect::menu_confirm, 0);
                    auto& scores = progress_save_manager->primary_profile()->scores[session.mode()];
                    const auto offset = menu_cursor.current_value() * sizeof(ProgressScore);
                    strcpy_s(reinterpret_cast<char*>(&scores) + offset + offsetof(ProgressScore, name), 10, replay_name);
                    strcpy_s(progress_save_manager->metadata().name, 10, replay_name);
                    goto show_result;
                }
            }
            process_sound.request_effect(sound_effect::menu_confirm, 0);
            break;
        }
        if (PAUSE_INPUT(pressed_bits, input_button::cancel)) {
            process_sound.request_effect(sound_effect::menu_cancel, 0);
            if (name_length == 0) {
                if (substate == pause_menu_state::replay_name_entry) {
                    pause_flags.mode = pause_replay_view::slot_list;
                    change_substate(pause_menu_state::replay_slot_select);
                }
            } else {
                --name_length;
                replay_name[name_length] = ' ';
            }
        }
        break;
    case pause_menu_state::replay_slot_select:
        if (substate_timer.less_than(10)) {
            break;
        }
        menu_cursor.snapshot();
        if (PAUSE_INPUT(repeated_or_pressed, input_button::up)) {
            menu_cursor.prev();
        }
        if (PAUSE_INPUT(repeated_or_pressed, input_button::down)) {
            menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        }
        if (PAUSE_INPUT(pressed_bits, input_button::confirm)) {
            pause_flags.mode = pause_replay_view::name_entry;
            change_substate(pause_menu_state::replay_name_entry);
            name_cursor = 0;
            name_cursor.set_count(std::strlen(name_entry_characters));
            name_cursor.set_wrapping(1);
            if (!stage_cleared || session.is_practice()) {
                current_replay_record->capture_session(0);
            } else {
                current_replay_record->capture_session(1);
            }
            strcpy_s(replay_name, 9, progress_save_manager->metadata().name);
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
            process_sound.request_effect(sound_effect::menu_confirm, 0);
            break;
        }
        if (PAUSE_INPUT(pressed_bits, input_button::cancel)) {
            pause_flags.mode = pause_replay_view::none;
            menu_cursor.restore();
            menu_cursor.set_count(6);
            menu_cursor.set_wrapping(1);
            menu_animation.interrupt(static_cast<std::int16_t>(menu_cursor.current_value() + 7));
            for (int slot = 0; slot < 25; ++slot) {
                release_scene_task(replay_tasks[slot]);
                replay_tasks[slot] = nullptr;
            }
            if (mode == pause_mode::paused) {
                change_substate(pause_menu_state::closing);
                menu_cursor = 1;
            } else {
                change_substate(pause_menu_state::selecting);
                menu_animation.enable_drawing_recursively();
                if (session.is_practice()) {
                    menu_cursor.exclude(0u);
                    menu_cursor.exclude(3u);
                }
            }
            process_sound.request_effect(sound_effect::menu_cancel, 0);
        }
        break;
    case pause_menu_state::manual:
        if (substate_timer.equals(20)) {
            menu_animation.disable_drawing_recursively();
            create_help_task();
            current_help->set_image_x(32.0f);
        }
        if (current_help && current_help->finished()) {
            release_scene_task(current_help);
            change_substate(pause_menu_state::selecting);
            menu_animation.enable_drawing_recursively();
        }
        break;
    case pause_menu_state::options:
        if (substate_timer.equals(20)) {
            { menu_animation.disable_drawing_recursively(); }
            // D3DXVECTOR3 and FVector must share a layout.
            static_assert(sizeof(D3DXVECTOR3) == sizeof(FVector));
            static_assert(alignof(D3DXVECTOR3) == alignof(FVector));
            D3DXVECTOR3 position(52.0f, 76.0f, 0.0f);
            create_option_task(reinterpret_cast<const FVector*>(&position));
            current_option->set_opened_from_pause(1);
        }
        if (substate_timer.greater_than(20) && !current_option) {
            change_substate(pause_menu_state::selecting);
            menu_animation.enable_drawing_recursively();
        }
        break;
    case pause_menu_state::closing:
        if (substate_timer.at_least(12)) {
            if (mode == pause_mode::paused) {
                finish_pause();
            } else if (mode == pause_mode::game_over) {
                finish_result();
            } else if (mode == pause_mode::clear_result) {
                finish_result();
            }
            switch (menu_cursor.current_value()) {
            case pause_menu_entry::resume:
                if (mode == pause_mode::paused) {
                    process_sound.resume_channels();
                    process_sound.queue_resume_music();
                } else if (mode == pause_mode::game_over) {
                    if (stage_cleared) {
                        process_graphics.set_next_scene(scene::retry_stage);
                    } else if (session.clamped_stage() == stage_number::extra) {
                        process_graphics.set_next_scene(scene::continue_game);
                    } else {
                        {
                            player_record(0)->set_lives(2);
                            player_record(0)->set_life_pieces(0);
                            player_record(0)->set_bombs(3);
                            player_record(0)->set_bomb_pieces(0);
                            player_record(0)->set_power(0);
                            player_record(0)->add_power_and_check_level(player_record(0)->starting_power() * 4);
                            player(0)->rebuild_option_animations(-1);
                            static_cast<FrontInf*>(front_task())->update_life_icons(
                                player_record(0)->clamped_lives(), player_record(0)->clamped_life_pieces(),
                                player_record(0)->clamped_max_lives());
                            static_cast<FrontInf*>(front_task())->update_bomb_icons(
                                player_record(0)->clamped_bombs(), player_record(0)->clamped_bomb_pieces(),
                                player_record(0)->clamped_max_bombs());
                            session.increment_continue_count();
                            session.set_credits(session.credits_value() - 1);
                            session.set_primary_score(0);
                        }
                        current_game_controller->game_flags.bits &= ~game_flag::paused;
                        process_sound.resume_channels();
                        process_sound.enqueue(2, -1, saved_music_name);
                        while (process_sound.poll()) {}
                        { process_sound.seek_music(saved_music_time); }
                        { default_timer_clock.set(saved_game_speed); }
                        if (current_front->has_dialogue()) {
                            current_front->dialogue_value()->resume_animation();
                        }
                        current_front->resume_animation();
                        window_state.present_sleep_profile = saved_present_sleep_profile;
                    }
                }
                break;
            case pause_menu_entry::quit_to_title:
                process_graphics.text_anm_file()->spawn("text", 3, -1, nullptr);
                {
                    secondary_animation.retire();
                    menu_animation.retire();
                    process_graphics.request_scene(scene::title);
                }
                if (session.clamped_stage() >= 4 && session.clamped_stage() <= 6 &&
                    mode == pause_mode::game_over && !session.is_practice() && !current_game_controller->replay_mode_value()) {
                    const auto shot = player_record(0)->main_stone_value();
                    if (progress_save_manager->continue_statistic(shot) < 9) {
                        const auto flag = player_record(0)->main_stone_value() + 1;
                        progress_save_manager->mark_continue_flag(flag);
                        const auto index = player_record(0)->main_stone_value();
                        progress_save_manager->increment_continue_statistic(index);
                    }
                }
                break;
            case pause_menu_entry::retry:
                process_graphics.text_anm_file()->spawn("text", 3, -1, nullptr);
                {
                    secondary_animation.retire();
                    menu_animation.retire();
                }
                if (current_game_controller->replay_mode_value()) {
                    process_graphics.set_next_scene(scene::restart_replay);
                } else if (session.is_practice()) {
                    process_graphics.set_next_scene(scene::retry_stage);
                } else if (session.mode() == difficulty::extra) {
                    process_graphics.set_next_scene(scene::retry_stage);
                } else {
                    process_graphics.set_next_scene(scene::retry_from_start);
                }
                break;
            }
            change_mode(pause_mode::inactive);
        }
        break;
    }
}

namespace th20 {

#undef PAUSE_INPUT

} // namespace th20
