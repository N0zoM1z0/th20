// TitleInf mode, handle-slot and callback members (original game/title.cpp).
#include "TitleInf.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "BulletCollisionHandle.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "GraphicsApi.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "ProgressSaveManager.hpp"
#include "InputState.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "Vector3.hpp"
#include <cstring>
#include "FunctionChain.hpp"
#include "InputInf.hpp"
#include "NativeAnimationChildHandleLookup.hpp"
#include "NativeEventDescendantPoolView.hpp"
#include "NativeFileClearPoolView.hpp"

namespace th20 {

extern InputInf* process_input_inf;
extern std::uint32_t native_input_latch_5b8858;
extern std::uint8_t keyboard_input_enabled;
void __fastcall cancel_animation_handle_mode2(const AnimationHandle& handle);
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);
extern const char native_front_resource_error_56f610[];
// Five-entry spell groups, each terminated by a negative index.
extern const std::int32_t title_spell_groups[][13][5];
// "test", "Stage 1".."Stage 6", "Extra", "Clear".
extern const char* stage_names[];
extern const char progress_metadata_default_name[];
extern ReplayRecord* current_replay_record;
extern const char* player_names[];
extern const char* shot_names[];
extern const char* difficulty_names[];
extern const char* stage_short_names[];
// Characters offered by the replay-name entry; the last three are commands.
extern const char* name_entry_characters;
extern InputButtonState* process_input_views[4];
void __fastcall cancel_animation_handle(const AnimationHandle& handle);
extern std::int32_t native_stage_entry_mode_5c6128;
// Menu selection to restore on the next entry, or -1.
extern std::int32_t title_resume_selection;
// Selection most recently confirmed or cancelled in the resume menu.
extern std::int32_t title_last_selection;
// Difficulty restored when the difficulty menu is left.
extern std::int32_t title_saved_difficulty;
// Selection that the following menu starts from.
extern std::int32_t title_next_selection;

// Channel-0 input read. The odd-channel guard is a compile-time false that the
// native /Od build still evaluates before testing the view pointer.
#define TITLE_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

std::int32_t TitleInf::load() {
    update_node = register_update_disabled(11, title_update_callback, this);
    draw_node = register_draw_disabled(89, title_draw_callback, this);
    AnimationFile* const file = static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->load_file(11, "title.anm");
    animation_file = file;
    if (!file) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    AnimationFile* const file_v = static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->load_file(12, "title_v.anm");
    animation_file_v = file_v;
    if (!file_v) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    cursor_24.set_wrapping(1);
    return 0;
}

std::int32_t TitleInf::select_entry(std::int32_t selected) {
    for (std::int32_t entry = 0; entry < 5; entry++) {
        if (entry == selected) {
            if (bullet_animation_handle_valid(entry_handles[entry]))
                cancel_animation_handle_mode2(entry_handles[entry]);
            if (entry_spells[entry] >= 0)
                send_event_2(progress_spell_defaults[entry_spells[entry]] + 0x7F);
        } else {
            if (bullet_animation_handle_valid(entry_handles[entry]))
                cancel_animation_handle_mode3(entry_handles[entry]);
            if (entry_spells[entry] >= 0)
                send_event_3(progress_spell_defaults[entry_spells[entry]] + 0x7F);
        }
    }
    return 0;
}

std::int32_t TitleInf::spell_group_attempted(std::int32_t group, std::int32_t row) {
    for (std::int32_t index = 0; index < 5; index++) {
        if (title_spell_groups[group][row][index] < 0) break;
        if (progress_save_manager_5c6108->fallback_profile()
                ->spells[title_spell_groups[group][row][index]].attempts[0] != 0)
            return 1;
    }
    return 0;
}

std::int32_t TitleInf::draw_practice_select() {
    switch (substate) {
    case 2:
    case 3: {
        Vector3 position(80.0f, 80.0f, 0.0f);
        current_ascii->set_font(7);
        if (mode_timer.at_least(10) || substate == 3) {
            position.x = 330.0f;
            position.y = 170.0f;
            for (std::int32_t stage = 1; stage < 7; stage++) {
                if (cursor_24.selected(stage - 1)) {
                    if (progress_save_manager_5c6108->primary_profile()
                            ->practice[session.mode()][stage - 1].available()) {
                        if (substate != 3 || mode_timer % 4 < 2)
                            current_ascii->set_color(0xFFFFFF00);
                        else
                            current_ascii->set_color(0xFF000000);
                    } else {
                        current_ascii->set_color(0xFFDFDFDF);
                    }
                } else {
                    current_ascii->set_color(0xFF808080);
                }
                if (!progress_save_manager_5c6108->primary_profile()
                         ->practice[session.mode()][stage - 1].available()) {
                    current_ascii->render_format(position, "%s", stage_names[stage]);
                    position.x += 144.0f;
                    current_ascii->render_format(position, "---------");
                    position.x -= 144.0f;
                } else {
                    current_ascii->render_format(position, "%s", stage_names[stage]);
                    position.x += 144.0f;
                    current_ascii->render_format(
                        position, "%.7d0", progress_save_manager_5c6108->primary_profile()
                                                ->practice[session.mode()][stage - 1].score);
                    position.x -= 144.0f;
                }
                position.y += 34.0f;
            }
        }
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        current_ascii->set_font(0);
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::draw_spell_practice() {
    switch (substate) {
    case 3:
        if (mode == 20) break;
    case 1:
    case 2: {
        Vector3 position(330.0f, 191.0f, 0.0f);
        current_ascii->set_font(2);
        current_ascii->set_shadow(1);
        for (std::int32_t entry = 0; entry < 5; entry++) {
            const std::int32_t spell = entry_spells[entry];
            if (spell > -1) {
                if (mode == 20 && entry == cursor_24.current_value()) {
                    if (progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].captures[1] != 0)
                        current_ascii->set_color(0xFF90D0FF);
                    else
                        current_ascii->set_color(0xFFB0B0B0);
                } else {
                    if (progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].captures[1] != 0)
                        current_ascii->set_color(0xFF60A0C0);
                    else
                        current_ascii->set_color(0xFF404040);
                }
                if (progress_save_manager_5c6108->fallback_profile()->spells[spell].attempts[0] != 0 ||
                    progress_save_manager_5c6108->fallback_profile()->spells[spell].attempts[1] != 0) {
                    current_ascii->render_format(
                        position, "SCORE %8llu0  %4d/%4d",
                        progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].field_d8,
                        progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].captures[1],
                        progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].attempts[1]);
                    if (progress_save_manager_5c6108->profile(
                            session.primary_profile_kind(), session.primary_character_index())
                            ->spells[spell].captures[0] != 0)
                        current_ascii->set_color(0xFF206060);
                    else
                        current_ascii->set_color(0xFF404040);
                    position.y += 10.0f;
                    if (progress_spell_defaults[spell] <= 4) {
                        current_ascii->render_format(
                            position, "GAME MODE        %4d/%4d",
                            progress_save_manager_5c6108->profile(
                                session.primary_profile_kind(), session.primary_character_index())
                                ->spells[spell].captures[0],
                            progress_save_manager_5c6108->profile(
                                session.primary_profile_kind(), session.primary_character_index())
                                ->spells[spell].attempts[0]);
                    }
                    position.y -= 10.0f;
                } else {
                    current_ascii->render_format(position, "SCORE        00  ----/----");
                }
            }
            position.y += 44.0f;
        }
        current_ascii->set_font(0);
        current_ascii->set_shadow(0);
        current_ascii->set_color(0xFFFFFFFF);
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::draw_replay_save() {
    switch (substate) {
    case 2: {
        Vector3 position(58.0f, 80.0f, 0.0f);
        current_ascii->set_shadow(1);
        for (std::int32_t slot = 0; slot < 25; slot++) {
            if (cursor_24.selected(slot))
                current_ascii->set_color(0xFFFFFF00);
            else
                current_ascii->set_color(0xFF808080);
            if (replay_records[slot] != nullptr) {
                ReplayInfo* const info = replay_records[slot]->info();
                std::tm parts{};
                localtime_s(&parts, &info->timestamp);
                current_ascii->render_format(
                    position, "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %2.1f%%", slot + 1,
                    info->name, parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday,
                    parts.tm_hour, parts.tm_min, player_names[info->character],
                    shot_names[info->shot[0]], difficulty_names[info->difficulty],
                    stage_short_names[info->stage], info->slowdown);
            } else {
                current_ascii->render_format(
                    position,
                    "No.%.2d -------- --/--/-- --:-- ------ ------- ------- --- ---%%", slot + 1);
            }
            position.y += 15.0f;
        }
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        break;
    }
    case 3: {
        const std::int32_t slot = replay_slot;
        Vector3 position(58.0f, 240.0f, 0.0f);
        if (mode_timer.less_than(10)) {
            position.y = (static_cast<float>(replay_slot * 15 + 80) - 240.0f) *
                             (10.0f - mode_timer.fraction()) / 10.0f + 240.0f;
        }
        ReplayInfo* const info = current_replay_record->info();
        std::tm parts;
        localtime_s(&parts, &info->timestamp);
        current_ascii->render_format(
            position, "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %2.1f%%", slot + 1,
            progress_metadata_default_name, parts.tm_year % 100, parts.tm_mon + 1,
            parts.tm_mday, parts.tm_hour, parts.tm_min,
            player_names[info->character * 9 + info->shot[0]],
            difficulty_names[info->difficulty], stage_short_names[8], info->slowdown);
        if (mode_timer.at_least(10)) {
            const std::int32_t character_count = std::strlen(name_entry_characters);
            Vector3 name_position(112.0f, 240.0f, 0.0f);
            current_ascii->set_color(0xFFFFFFFF);
            current_ascii->render_format(name_position, "%s", replay_name);
            name_position.x += replay_name_length * 9;
            if (replay_name_length == 8) name_position.x -= 9.0f;
            current_ascii->set_color(0xFFFFFF00);
            current_ascii->render_format(name_position, "_");
            current_ascii->set_color(0xFFFFFFFF);
            name_position.x = 48.0f;
            Vector3 key_position(212.0f, 360.0f, 0.0f);
            for (std::int32_t key = 0; key < character_count; key++) {
                if (name_cursor.selected(key))
                    current_ascii->set_color(0xFFFFFF00);
                else
                    current_ascii->set_color(0xFF808080);
                if (key < character_count - 3) {
                    current_ascii->render_format(key_position, "%c", name_entry_characters[key]);
                } else {
                    current_ascii->render_format(
                        key_position, "%c",
                        key == character_count - 3 ? 0x81
                                                   : (key == character_count - 2 ? 0x7F : 0x80));
                }
                if (key % 13 == 12) {
                    key_position.x = 320.0f - 108.0f;
                    key_position.y += 16.0f;
                } else {
                    key_position.x += 18.0f;
                }
            }
            current_ascii->set_color(0xFFFFFFFF);
        }
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::update_three_option_menu() {
    std::int32_t slot = 78;
    switch (substate) {
    case 0:
        if (handle_390 == 0)
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        cursor_24.set_count(3);
        cursor_24.set_wrapping(1);
        interrupt_and_clear_handle(slot);
        spawn_handle(slot);
        send_event_3(slot);
        interrupt_handle(slot, static_cast<std::int16_t>(cursor_24 + 7));
        spawn_handle(46);
        set_substate(1);
    case 1:
        if (mode_timer.greater_than(6)) set_substate(2);
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10) || TITLE_INPUT(repeated_or_pressed, 0x40))
            cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20) || TITLE_INPUT(repeated_or_pressed, 0x80))
            cursor_24.next();
        if (cursor_24.changed()) {
            process_sound.request_effect(10, 0);
            send_event_3(slot);
            interrupt_handle(slot, static_cast<std::int16_t>(cursor_24 + 7));
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            interrupt_and_clear_handle(slot);
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            interrupt_handle(slot, 6);
            if (session.mode() < 4)
                find_child(slot, cursor_24.current_value() + 0x30).interrupt(2);
            else
                find_child(slot, 0x34).interrupt(2);
            set_substate(3);
            process_sound.request_effect(7, 0);
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(14)) {
            interrupt_and_clear_handle(46);
            switch (cursor_24.current_value()) {
            case 2:
                set_mode(0x17);
                break;
            default:
                set_mode(0xB);
                break;
            }
            cursor_24.save();
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(46);
            set_mode(1);
            cancel_animation_handle(handle_390);
            handle_390 = 0;
            set_mode(1);
            cursor_24.restore();
        }
    }
    return 1;
}

std::int32_t TitleInf::update_resume_menu() {
    switch (substate) {
    case 0:
        if (handle_390 == 0)
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        cursor_24.set_count(7);
        cursor_24.clear_exclusions();
        send_event(12, 47);
        if (!handle_alive(85)) spawn_handle(85);
        set_substate(1);
        if (native_stage_entry_mode_5c6128 == 5) {
            cursor_24 = title_resume_selection;
            title_resume_selection = -1;
            send_event_3(85);
            send_event(85, static_cast<std::int16_t>(cursor_24 + 7));
            send_event(85, 6);
            send_event_3(0x88);
            goto finish;
        }
        spawn_handle(44);
    case 1:
        if (mode_timer.greater_than(10)) {
            set_substate(2);
            send_event_3(85);
            interrupt_handle(85, static_cast<std::int16_t>(cursor_24 + 7));
            send_event_3(0x88);
        }
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10)) cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20)) cursor_24.next();
        if (cursor_24.changed()) {
            process_sound.request_effect(10, 0);
            send_event_3(85);
            interrupt_handle(85, static_cast<std::int16_t>(cursor_24 + 7));
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            title_last_selection = cursor_24.current_value();
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            interrupt_handle(85, 6);
            set_substate(3);
            process_sound.request_effect(7, 0);
            title_last_selection = cursor_24.current_value();
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(20)) {
        finish:
            interrupt_and_clear_handle(44);
            set_mode(19);
            confirmed_selection = cursor_24.current_value();
            cursor_24.save();
            cursor_24 = 0;
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(44);
            interrupt_and_clear_handle(85);
            send_event(12, 48);
            set_mode(7);
            cursor_24.restore();
        }
    }
    return 1;
}

std::int32_t TitleInf::update_difficulty_menu() {
    std::int32_t slot = session.mode() < 4 ? 0x3A : 0x3B;
    switch (substate) {
    case 0:
        if (handle_390 == 0)
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        cursor_24.set_count(session.mode() < 4 ? 4 : 1);
        cursor_24.set_wrapping(0);
        interrupt_and_clear_handle(slot);
        spawn_handle(slot);
        send_event_3(slot);
        interrupt_handle(slot, static_cast<std::int16_t>(cursor_24 + 7 + 6));
        if (native_stage_entry_mode_5c6128 == 4) {
            cursor_24 = session.mode();
            send_event_3(slot);
            send_event(slot, static_cast<std::int16_t>(cursor_24 + 7));
            send_event(slot, 6);
            find_child(slot, cursor_24.current_value() + 0x30).interrupt(2);
            goto finish;
        }
        spawn_handle(0x22);
        set_substate(1);
        if (session.mode() < 4) {
            if (!progress_save_manager_5c6108->statistic_complete(0))
                find_child(slot, 0x11).clear_flag0_recursively();
            if (!progress_save_manager_5c6108->statistic_complete(1))
                find_child(slot, 0x12).clear_flag0_recursively();
            if (!progress_save_manager_5c6108->statistic_complete(2))
                find_child(slot, 0x13).clear_flag0_recursively();
            if (!progress_save_manager_5c6108->statistic_complete(3))
                find_child(slot, 0x14).clear_flag0_recursively();
        } else {
            if (!progress_save_manager_5c6108->statistic_complete(4))
                find_child(slot, 0x15).clear_flag0_recursively();
        }
    case 1:
        if (mode_timer.greater_than(6)) set_substate(2);
        break;
    case 2:
        if (session.mode() < 4) {
            cursor_24.snapshot();
            if (TITLE_INPUT(repeated_or_pressed, 0x10) || TITLE_INPUT(repeated_or_pressed, 0x40))
                cursor_24.prev();
            if (TITLE_INPUT(repeated_or_pressed, 0x20) || TITLE_INPUT(repeated_or_pressed, 0x80))
                cursor_24.next();
            if (cursor_24.changed()) {
                process_sound.request_effect(10, 0);
                send_event_3(slot);
                interrupt_handle(slot, static_cast<std::int16_t>(cursor_24 + 7));
            }
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            interrupt_and_clear_handle(slot);
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            interrupt_handle(slot, 6);
            if (session.mode() < 4)
                find_child(slot, cursor_24.current_value() + 0x30).interrupt(2);
            else
                find_child(slot, 0x34).interrupt(2);
            set_substate(3);
            process_sound.request_effect(7, 0);
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(14)) {
            interrupt_and_clear_handle(0x22);
        finish:
            set_mode(6);
            if (session.mode() < 4) {
                session.set_mode(cursor_24.current_value());
                title_saved_difficulty = session.mode();
            }
            cursor_24.save();
            cursor_24.set_wrapping(1);
            cursor_24.set_count(2);
            cursor_24 = title_next_selection;
            session.set_player_field_08(title_next_selection);
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(0x22);
            if (session.field_70_nonzero()) {
                title_saved_difficulty = cursor_24.current_value();
                session.set_mode(title_saved_difficulty);
                set_mode(1);
                cancel_animation_handle(handle_390);
                handle_390 = 0;
                set_mode(1);
            } else if (session.mode() < 4) {
                set_mode(1);
                session.set_mode(cursor_24.current_value());
                title_saved_difficulty = cursor_24.current_value();
            } else {
                session.set_mode(title_saved_difficulty);
                set_mode(1);
                cancel_animation_handle(handle_390);
                handle_390 = 0;
                set_mode(1);
            }
            cursor_24.restore();
        }
    }
    return 1;
}

std::int32_t __cdecl title_sample_keyboard(std::uint8_t* state) {
    std::memset(state, 0, 0x100);
    if (keyboard_input_enabled) {
        const HRESULT result =
            process_input_inf->keyboard_device()->GetDeviceState(0x100, state);
        if (result == DIERR_INPUTLOST)
            process_input_inf->keyboard_device()->Acquire();
        else if (result != DI_OK)
            process_input_inf->keyboard_device()->Acquire();
        return 1;
    }
    return 0;
}

void TitleInf::enable() {
    process_input_inf->initialize_devices();
    update_node->enable();
    draw_node->enable();
    native_input_latch_5b8858 = 1;
}

void TitleInf::set_mode(std::int32_t next) {
    previous_mode = mode;
    mode = next;
    substate = 0;
    mode_timer = 0;
}

void TitleInf::set_substate(std::int32_t next) {
    substate = next;
    mode_timer = 0;
}

void TitleInf::spawn_handle(std::int32_t slot) {
    handles[slot] = animation_file->spawn("title", slot, -1, nullptr);
}

void TitleInf::interrupt_and_clear_handle(std::int32_t slot) {
    // The native NOP after this call marks a scope boundary in the original.
    {
        current_animation_pool->interrupt_handle(handles[slot].value, 1);
    }
    handles[slot] = 0;
}

void TitleInf::interrupt_handle(std::int32_t slot, std::int32_t event) {
    current_animation_pool->interrupt_handle(handles[slot].value, event);
}

void TitleInf::retire_handle(std::int32_t slot) {
    current_animation_pool->retire_handle(handles[slot].value);
}

void TitleInf::send_event_2(std::int32_t slot) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, 2);
}

void TitleInf::send_event_3(std::int32_t slot) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, 3);
}

void TitleInf::send_event(std::int32_t slot, std::int32_t event) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, event);
}

std::int32_t TitleInf::handle_alive(std::int32_t slot) {
    return current_animation_pool->resolve_handle(handles[slot].value) != nullptr;
}

AnimationHandle TitleInf::find_child(std::int32_t slot, std::int32_t identifier) {
    return static_cast<NativeAnimationHandleForwardView&>(handles[slot])
        .find_child_handle_44c7b0(identifier, 0);
}

void TitleInf::release_title_file() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(1);
}

std::int32_t __cdecl title_update_callback(void* title) {
    return static_cast<TitleInf*>(title)->update_frame();
}

std::int32_t __cdecl title_draw_callback(void* title) {
    return static_cast<TitleInf*>(title)->draw_frame();
}

} // namespace th20
