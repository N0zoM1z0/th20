#include "TitleInf.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <windows.h>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern std::int32_t native_stage_entry_mode_5c6128;
std::int32_t title_saved_replay_slot;
extern char native_replay_filename_5c4b20[256];
extern AnimationHandle title_practice_effect;

void release_scene_task_4217c0(void* task);
void __fastcall cancel_animation_handle(const AnimationHandle& handle);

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
    case 0: {
        cursor_24.set_count(25);
        cursor_24 = title_saved_replay_slot % 25;
        cursor_108.set_count(3);
        cursor_108 = title_saved_replay_slot / 25;
        cursor_108.set_wrapping(1);
        title_saved_replay_slot = 0;
        if (handle_390 == 0) {
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        }
        spawn_handle(38);
        set_substate(1);
        replay_records.fill(nullptr);
        field_5734 = 0;
        title_flags.replay_read_finished = 0;
        title_flags.replay_read_cancelled = 0;
        music_loader.start(load_title_replays, static_cast<void*>(this));
        if (!handle_alive(0)) {
            spawn_handle(0);
            send_event_3(0);
        }
        [[fallthrough]];
    }
    case 1:
        if (mode_timer.greater_than(6)) set_substate(2);
        break;
    case 2:
        cursor_24.snapshot();
        cursor_108.snapshot();
        if (REPLAY_INPUT(repeated_or_pressed, 0x10)) cursor_24.prev();
        if (REPLAY_INPUT(repeated_or_pressed, 0x20)) cursor_24.next();
        if (REPLAY_INPUT(repeated_or_pressed, 0x40)) cursor_108.prev();
        if (REPLAY_INPUT(repeated_or_pressed, 0x80)) cursor_108.next();
        if (cursor_108.changed()) process_sound.request_effect(10, 0);
        if (cursor_24.changed()) process_sound.request_effect(10, 0);
        if (REPLAY_INPUT(pressed_bits, 0x106)) {
            set_substate(5);
            process_sound.request_effect(9, 0);
            title_flags.replay_read_cancelled = 1;
            break;
        }
        if (REPLAY_INPUT(pressed_bits, 0x80001)) {
            if (replay_records[cursor_24.current_value() + cursor_108.current_value() * 25]) {
                set_substate(4);
                replay_slot = cursor_24.current_value() + cursor_108.current_value() * 25;
                cursor_24.save();
                process_sound.request_effect(7, 0);
                cursor_24.set_count(7);
                cursor_24 = 0;
                for (int i = 0; i < 7; ++i) {
                    if (!replay_records[replay_slot]->stage(i + 1)) cursor_24.exclude(i);
                }
                {
                    cursor_24.prev();
                    cursor_24.next();
                    const ReplayInfo* info = replay_records[replay_slot]->info();
                    if (info->flags.spell_practice == 1) {
                        goto confirm_stage;
                    }
                }
            }
            break;
        }
        break;
    case 4:
        if (mode_timer.less_than(15)) break;
        cursor_24.snapshot();
        if (REPLAY_INPUT(repeated_or_pressed, 0x10)) cursor_24.prev();
        if (REPLAY_INPUT(repeated_or_pressed, 0x20)) cursor_24.next();
        if (cursor_24.changed()) process_sound.request_effect(10, 0);
        if (REPLAY_INPUT(pressed_bits, 0x106)) {
            cursor_24.restore();
            cursor_24.set_count(25);
            cursor_24.clear_exclusions();
            set_substate(2);
            process_sound.request_effect(9, 0);
            break;
        }
        if (REPLAY_INPUT(pressed_bits, 0x80001)) {
        confirm_stage:
            field_573c = cursor_24.current_value();
            set_substate(3);
            title_flags.replay_read_cancelled = 1;
            process_sound.request_effect(50, 0);
            process_graphics.fade_music(0.05f);
        }
        break;
    case 3:
        if (!particle_effect_info_for_session_437520(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        {
            if (mode_timer.equals(2)) {
                title_practice_effect = particle_effect_info_for_session_437520(0)->spawn_effect_variant(0, nullptr, nullptr);
                title_practice_effect.interrupt_plus_7(0);
                current_ascii->create_transition_animation(480.0f, 392.0f);
            }
            if (mode_timer.at_least(32) && title_flags.replay_read_finished) {
                set_mode(2);
                session.set_stage(field_573c + 1);
                process_graphics.set_next_scene_4be250(13);
                strcpy_s(native_replay_filename_5c4b20, 256, replay_records[replay_slot]->source_path());
                ReplayInfo* info = replay_records[replay_slot]->info();
                session.set_player_field_08(info->character);
                player_record(0)->set_field_0c(info->shot[0]);
                player_record(0)->set_field_14(info->shot[1]);
                player_record(0)->set_field_10(info->shot[2]);
                player_record(0)->set_field_18(info->shot[3]);
                session.set_mode(info->difficulty);
                if (info->flags.spell_practice == 1) {
                    session.set_field_70(2);
                    session.set_practice_spell(info->spell);
                } else {
                    session.set_field_70(0);
                    session.set_practice_spell(-1);
                }
                native_stage_entry_mode_5c6128 = 2;
                title_saved_replay_slot = replay_slot;
            }
        }
        break;
    case 5:
        if (mode_timer.at_least(6) && title_flags.replay_read_finished) {
            for (int i = 0; i < 100; ++i) release_scene_task_4217c0(replay_records[i]);
            replay_records.fill(nullptr);
            interrupt_and_clear_handle(38);
            cancel_animation_handle(handle_390);
            handle_390 = 0;
            set_mode(1);
            cursor_24.restore();
        }
    }
    return 1;
}

namespace th20 {
#undef REPLAY_INPUT
} // namespace th20
