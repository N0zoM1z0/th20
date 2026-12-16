#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TitleInf.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <windows.h>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern std::int32_t title_return_menu;
std::int32_t title_saved_replay_slot;
extern char selected_replay_path[256];

void release_scene_task(void* task);
void __fastcall cancel_animation_handle(const SprtID& handle);

} // namespace th20

using namespace th20;

void TitleInf::scan_replay_files() {
    char filename[64];
    for (int slot = 1; slot <= 25; ++slot) {
        sprintf_s(filename, sizeof(filename), "th20_%.2d.rpy", slot);
        replay_records[slot - 1] = load_replay(filename);
        if (title_flags.replay_read_cancelled) break;
    }
    {
        std::filesystem::path path(window_state.user_data_directory);
        path /= "replay";
        path /= "th20_ud????.rpy";
        auto narrow = path.string();
        const char* name = narrow.c_str();
        wchar_t pattern[4096];
        MultiByteToWideChar(932, 0, name, -1, pattern, sizeof(pattern));
        WIN32_FIND_DATAW entry;
        HANDLE search = FindFirstFileW(pattern, &entry);
        if (search != INVALID_HANDLE_VALUE) {
            for (int slot = 25; slot < 75; ++slot) {
                char replay_name[4096];
                WideCharToMultiByte(932, 0, entry.cFileName, -1, replay_name, sizeof(replay_name), nullptr, nullptr);
                path = replay_name;
                path = path.filename();
                narrow = path.string();
                name = narrow.c_str();
                replay_records[slot] = load_replay(name);
                if (title_flags.replay_read_cancelled) break;
                if (!FindNextFileW(search, &entry)) break;
            }
        }
        FindClose(search);
    }
    title_flags.replay_read_finished = 1;
    title_flags.replay_read_cancelled = 0;
}

namespace th20 {

std::int32_t load_title_replays(void*) {
    current_title->scan_replay_files();
    return 0;
}

#define REPLAY_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_replay_list() {
    switch (substate) {
    case replay_list_state::opening: {
        menu_cursor.set_count(25);
        menu_cursor = title_saved_replay_slot % 25;
        page_cursor.set_count(3);
        page_cursor = title_saved_replay_slot / 25;
        page_cursor.set_wrapping(1);
        title_saved_replay_slot = 0;
        if (submenu_animation == 0) {
            submenu_animation = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        }
        spawn_handle(38);
        set_substate(replay_list_state::fading_in);
        replay_records.fill(nullptr);
        unread_replay_list_word = 0;
        title_flags.replay_read_finished = 0;
        title_flags.replay_read_cancelled = 0;
        music_loader.start(load_title_replays, static_cast<void*>(this));
        if (!handle_alive(0)) {
            spawn_handle(0);
            send_event_3(0);
        }
        [[fallthrough]];
    }
    case replay_list_state::fading_in:
        if (mode_timer.greater_than(6)) set_substate(replay_list_state::selecting_replay);
        break;
    case replay_list_state::selecting_replay:
        menu_cursor.snapshot();
        page_cursor.snapshot();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::up)) menu_cursor.prev();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::down)) menu_cursor.next();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::left)) page_cursor.prev();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::right)) page_cursor.next();
        if (page_cursor.changed()) process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        if (menu_cursor.changed()) process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        if (REPLAY_INPUT(pressed_bits, input_button::cancel)) {
            set_substate(replay_list_state::leaving);
            process_sound.request_effect(sound_effect::menu_cancel, 0);
            title_flags.replay_read_cancelled = 1;
            break;
        }
        if (REPLAY_INPUT(pressed_bits, input_button::confirm)) {
            if (replay_records[menu_cursor.current_value() + page_cursor.current_value() * 25]) {
                set_substate(replay_list_state::selecting_stage);
                replay_slot = menu_cursor.current_value() + page_cursor.current_value() * 25;
                menu_cursor.save();
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                menu_cursor.set_count(7);
                menu_cursor = 0;
                for (int i = 0; i < 7; ++i) {
                    if (!replay_records[replay_slot]->stage(i + 1)) menu_cursor.exclude(i);
                }
                {
                    menu_cursor.prev();
                    menu_cursor.next();
                    const ReplayInfo* info = replay_records[replay_slot]->info();
                    if (info->flags.spell_practice == 1) {
                        goto confirm_stage;
                    }
                }
            }
            break;
        }
        break;
    case replay_list_state::selecting_stage:
        if (mode_timer.less_than(15)) break;
        menu_cursor.snapshot();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::up)) menu_cursor.prev();
        if (REPLAY_INPUT(repeated_or_pressed, input_button::down)) menu_cursor.next();
        if (menu_cursor.changed()) process_sound.request_effect(sound_effect::menu_cursor_move, 0);
        if (REPLAY_INPUT(pressed_bits, input_button::cancel)) {
            menu_cursor.restore();
            menu_cursor.set_count(25);
            menu_cursor.clear_exclusions();
            set_substate(replay_list_state::selecting_replay);
            process_sound.request_effect(sound_effect::menu_cancel, 0);
            break;
        }
        if (REPLAY_INPUT(pressed_bits, input_button::confirm)) {
        confirm_stage:
            replay_start_stage = menu_cursor.current_value();
            set_substate(replay_list_state::starting_replay);
            title_flags.replay_read_cancelled = 1;
            process_sound.request_effect(sound_effect::game_start, 0);
            process_graphics.fade_music(0.05f);
        }
        break;
    case replay_list_state::starting_replay:
        if (!particle_effect_info_for_session(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        {
            if (mode_timer.equals(2)) {
                process_graphics.title_transition_effect = particle_effect_info_for_session(0)->spawn_effect_variant(0, nullptr, nullptr);
                process_graphics.title_transition_effect.interrupt_plus_7(0);
                current_ascii->create_transition_animation(480.0f, 392.0f);
            }
            if (mode_timer.at_least(32) && title_flags.replay_read_finished) {
                set_mode(title_mode::leaving_title);
                session.set_stage(replay_start_stage + 1);
                process_graphics.set_next_scene(scene::replay);
                strcpy_s(selected_replay_path, 256, replay_records[replay_slot]->source_path());
                ReplayInfo* info = replay_records[replay_slot]->info();
                session.set_primary_character(info->character);
                player_record(0)->set_main_stone(info->shot[0]);
                player_record(0)->set_unfocused_stone(info->shot[1]);
                player_record(0)->set_focused_stone(info->shot[2]);
                player_record(0)->set_passive_stone(info->shot[3]);
                session.set_mode(info->difficulty);
                if (info->flags.spell_practice == 1) {
                    session.set_practice_mode(practice_kind::spell);
                    session.set_practice_spell(info->spell);
                } else {
                    session.set_practice_mode(practice_kind::none);
                    session.set_practice_spell(-1);
                }
                title_return_menu = 2;
                title_saved_replay_slot = replay_slot;
            }
        }
        break;
    case replay_list_state::leaving:
        if (mode_timer.at_least(6) && title_flags.replay_read_finished) {
            for (int i = 0; i < 100; ++i) release_scene_task(replay_records[i]);
            replay_records.fill(nullptr);
            interrupt_and_clear_handle(38);
            cancel_animation_handle(submenu_animation);
            submenu_animation = 0;
            set_mode(title_mode::main_menu);
            menu_cursor.restore();
        }
    }
    return 1;
}

namespace th20 {
#undef REPLAY_INPUT
} // namespace th20
