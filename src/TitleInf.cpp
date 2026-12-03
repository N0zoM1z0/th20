// TitleInf mode, handle-slot and callback members (original game/title.cpp).
#include "TitleInf.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "BulletCollisionHandle.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"
#include "SpriteVertices.hpp"
#include <mutex>
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "ProgressRanges.hpp"
#include "ProgressSaveManager.hpp"
#include "InputState.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include <ctime>
#include "Session.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "TrophyText.hpp"
#include "Vector3.hpp"
#include "WeaponStoneInfo.hpp"
#include <cstring>
#include "FunctionChain.hpp"
#include "InputInf.hpp"
#include "NativeAnimationChildHandleLookup.hpp"
#include "NativeEventDescendantPoolView.hpp"
#include "NativeFileClearPoolView.hpp"
#include "NativeScreenEffect.hpp"
#include "ReplayRecords.hpp"
#include <random>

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
// Full Japanese character names.
extern const char* player_full_names[];
// Sets the color of a main-menu entry from the cursor state and offsets
// POSITION by the shake table (0x0046B590).
void style_menu_entry(Vector3* position, std::int32_t entry, Cursor* cursor, std::int32_t flash,
                      std::int32_t shake);
// Main-menu entry labels, starting with "Game Start".
// Replay-list row formats: game, empty, user file, empty user file, spell practice.
extern const char* title_replay_formats[5];
extern const char* title_menu_labels[];
// Scene task that owns the screen; 0x0052C730 tests its finished bit (+0x20 bit 3).
struct NativeTitleSceneTaskView { std::uint32_t finished_52c730(); };
void release_scene_task_4217c0(void* task);
extern std::int32_t native_screen_stopped_5ba518;
extern std::int32_t native_starting_mode_5afcfc;
extern char native_replay_filename_5c4b20[];
extern GameRandom process_bullet_random;
// Demo replays played from the idle title, in turn.
extern const char* title_demo_replays[4];
// Character and shot restored when returning to the title from a game.
extern std::int32_t title_saved_character;
extern std::int32_t title_saved_shot;
// Notice task shown on the main menu; 0x00426370 reads its finished word (+0x90).
struct NativeTitleNoticeTaskView { std::int32_t finished_426370(); };
extern void* native_scene_task_5c5b38;
struct NoticeInf;
// Creates the notice task for a saved metadata event (game/notice.cpp, 0x004DFB90).
NoticeInf* create_notice(std::uint32_t event);
// Option and help screens, opened from the main menu.
struct OptionTaskInf;
struct HelpInf;
// Creates the option task at POSITION (game/option.cpp, 0x004E1080).
OptionTaskInf* create_option_task(const Vector3* position);
// Creates the help task (game/help.cpp, 0x004BFC70).
HelpInf* create_help_task();
// Help task: 0x004E6770 reads its finished word (+0xA8); 0x004E6B10 sets +0xAC.
struct NativeTitleHelpTaskView {
    std::int32_t finished_4e6770();
    void set_field_ac_4e6b10(float value);
};
extern void* native_scene_task_5c60b8;
extern void* native_scene_task_5c4d24;
// Spell entry restored when the spell-practice list is re-entered.
extern std::int32_t title_spell_selection;
// Key state sampled by title_sample_keyboard for the practice stage shortcut.
extern std::uint8_t title_keyboard_keys[256];
std::int32_t __cdecl title_sample_keyboard(std::uint8_t* keys);
// Effect that fades the title out when a practice stage starts.
extern AnimationHandle title_practice_effect;
// Nonzero while a scene task owns the screen; the title skips its draw.
extern void* native_scene_task_5c49e8;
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
// Selection that the profile menu starts from.
extern std::int32_t title_profile_selection;
// Spell row restored when the spell-practice menu is re-entered.
extern std::int32_t title_spell_row;
// Eight comment lines shown instead of an unheard track's comment.
extern const char* title_music_spoiler_warning[8];
extern std::int32_t native_screen_draw_extent_x_5b87f8;
extern std::int32_t native_screen_draw_extent_y_5b87fc;
extern GameRandom progress_random;
namespace scalar_math {
// Defined with the horizontal player shot (0x004FE850).
float absolute_forward(float value);
}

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

std::int32_t TitleInf::update_character_menu() {
    std::int32_t slot = session.mode() == 4 ? 0xE : 0xC;
    switch (substate) {
    case 0:
        cursor_24.set_count(2);
        if (session.mode() == 4) {
            if (!progress_save_manager_5c6108->any_configuration_available(cursor_24.current_value())) {
                for (auto character : ProgressCharacters::all) {
                    if (progress_save_manager_5c6108->any_configuration_available(character)) {
                        cursor_24 = character;
                        break;
                    }
                }
            }
            // Unsigned: the native calls the unsigned Cursor::exclude overload.
            for (std::uint32_t character : ProgressCharacters::all) {
                if (!progress_save_manager_5c6108->any_configuration_available(character))
                    cursor_24.exclude(character);
            }
        }
        if (!handle_alive(0x23)) spawn_handle(0x23);
        if (!handle_alive(slot)) {
            interrupt_and_clear_handle(slot);
            spawn_handle(slot);
            send_event_3(slot);
            interrupt_handle(slot, static_cast<std::int16_t>(cursor_24.current_value() + 7));
        } else {
            send_event_3(slot);
            interrupt_handle(slot, static_cast<std::int16_t>(cursor_24.current_value() + 7));
        }
        set_substate(1);
        if (!progress_save_manager_5c6108->statistic_in_all_profiles(session.mode(), 0))
            find_child(slot, 0xF).clear_flag0_recursively();
        else
            find_child(slot, 0xF).set_flag0_recursively();
        if (!progress_save_manager_5c6108->statistic_in_all_profiles(session.mode(), 1))
            find_child(slot, 0x10).clear_flag0_recursively();
        else
            find_child(slot, 0x10).set_flag0_recursively();
        if (native_stage_entry_mode_5c6128 == 4 || native_stage_entry_mode_5c6128 == 5) {
            cursor_24 = session.primary_profile_kind();
            send_event(slot, static_cast<std::int16_t>(cursor_24.current_value() + 7));
            find_child(slot, cursor_24.current_value() + 6).interrupt(6);
            find_child(slot, cursor_24.current_value() + 8).interrupt(6);
            find_child(slot, 4).interrupt(6);
            find_child(slot, 5).interrupt(6);
            goto finish;
        }
    case 1:
        if (mode_timer.greater_than(6)) {
            set_substate(2);
            find_child(slot, 6).interrupt_offset_7(progress_save_manager_5c6108->configuration_choice(0, 0) / 2 + 30);
            find_child(slot, 7).interrupt_offset_7(progress_save_manager_5c6108->configuration_choice(0, 1) / 2 + 30);
        }
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x40)) {
            process_sound.request_effect(10, 0);
            send_event(slot, static_cast<std::int16_t>(cursor_24.current_value() + 0x19));
            cursor_24.prev();
            interrupt_handle(slot, static_cast<std::int16_t>(cursor_24.current_value() + 0xD));
        }
        if (TITLE_INPUT(repeated_or_pressed, 0x80)) {
            process_sound.request_effect(10, 0);
            send_event(slot, static_cast<std::int16_t>(cursor_24.current_value() + 0x13));
            cursor_24.next();
            interrupt_handle(slot, static_cast<std::int16_t>(cursor_24.current_value() + 7));
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            find_child(slot, cursor_24.current_value() + 6).interrupt(6);
            find_child(slot, cursor_24.current_value() + 8).interrupt(6);
            find_child(slot, 4).interrupt(6);
            find_child(slot, 5).interrupt(6);
            process_sound.request_effect(7, 0);
            set_substate(3);
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(14)) {
        finish:
            progress_save_manager_5c6108->commit();
            set_mode(7);
            session.set_player_field_08(cursor_24.current_value());
            title_next_selection = session.primary_profile_kind();
            cursor_24.save();
            cursor_24.set_wrapping(1);
            cursor_24.set_count(9);
            cursor_24 = title_profile_selection;
            weapon_stone_info(0)->configure_main_weapon(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(0, session.primary_profile_kind()));
            weapon_stone_info(0)->configure_unfocused_weapon(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(1, session.primary_profile_kind()));
            weapon_stone_info(0)->configure_focused_weapon(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(2, session.primary_profile_kind()));
            weapon_stone_info(0)->configure_passive_weapon(session.primary_profile_kind(),
                progress_save_manager_5c6108->configuration_choice(3, session.primary_profile_kind()));
            find_child(slot, 0xF).clear_flag0_recursively();
            find_child(slot, 0x10).clear_flag0_recursively();
            interrupt_handle(slot, 6);
            interrupt_and_clear_handle(0x23);
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            progress_save_manager_5c6108->commit();
            if (!session.field_70_is_two()) {
                interrupt_and_clear_handle(slot);
                interrupt_and_clear_handle(0x23);
                set_mode(5);
                session.set_player_field_08(cursor_24.current_value());
                cursor_24.restore();
                title_next_selection = session.primary_profile_kind();
            } else {
                interrupt_and_clear_handle(slot);
                interrupt_and_clear_handle(0x23);
                set_mode(1);
                session.set_player_field_08(cursor_24.current_value());
                cursor_24.restore();
                title_next_selection = session.primary_profile_kind();
            }
        }
    }
    return 1;
}

void TitleInf::update_background_wave() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    if (background_mesh) {
        SpriteTexturedVertex* vertex = background_mesh->vertices;
        Vector3* position = background_mesh->positions;
        background_mesh->initialize_surface_grid(0.0f, 0.0f,
            static_cast<float>(native_screen_draw_extent_x_5b87f8),
            static_cast<float>(native_screen_draw_extent_y_5b87fc));
        Vector3 offset;
        Vector3 center(process_graphics.viewports[2].offset_x + native_screen_draw_extent_x_5b87f8 / 2.0f,
                       process_graphics.viewports[2].offset_y + native_screen_draw_extent_y_5b87fc / 2.0f,
                       0.0f);
        Angle angle;
        float range = 1000.0f;
        float amplitude = 30.0f;
        auto fade = [](std::int32_t base, float strength, float wave) -> std::uint8_t {
            float value = static_cast<float>(base);
            value -= value * wave / 1.0f * strength;
            std::int32_t result = static_cast<std::int32_t>(value);
            if (result < 0)
                result = 0;
            else if (result > 255)
                result = 255;
            return static_cast<std::uint8_t>(result);
        };
        for (std::int32_t column = 0; column < background_mesh->columns; column++) {
            for (std::int32_t row = 0; row < background_mesh->rows; row++) {
                float diagonal = vertex->position.x - vertex->position.y;
                float falloff = scalar_math::absolute_forward(wave_position - diagonal);
                if (falloff > range)
                    falloff = 0.0f;
                else
                    falloff = (range - falloff) / range;
                float t = (wave_position - diagonal) / 40.0f;
                angle = 3.1415927410125732f * 2.0f * t / 60.0f;
                float sine = -scalar_math::sine(angle);
                float cosine = -scalar_math::cosine(angle);
                if (column != 0 && column != background_mesh->columns - 1 && row != 0 &&
                    row != background_mesh->rows - 1) {
                    offset.x = sine * amplitude * falloff;
                    offset.y = cosine * amplitude * falloff;
                    vertex->position += offset;
                }
                t = -sine + cosine;
                vertex->channels.red = fade(wave_red, falloff, t);
                vertex->channels.green = fade(wave_green, falloff, t);
                vertex->channels.blue = fade(wave_blue, falloff, t);
                vertex->channels.alpha = wave_alpha;
                position++;
                vertex++;
            }
        }
        wave_position += 8.0f;
        if (wave_position > 3000.0f)
            wave_position -= progress_random.next() % 1000 + 4000.0f;
        background_mesh->update_strips();
    }
}

std::int32_t TitleInf::draw_spell_list(std::int32_t group, std::int32_t row,
                                      std::int32_t* entries, std::int32_t selected) {
    std::int32_t spell = 0;
    char name[193];
    for (std::int32_t entry = 0; entry < 5; entry++)
        entries[entry] = -2;
    if (mode_timer.less_than(2)) {
        for (std::int32_t slot = 0; slot < 7; slot++)
            retire_handle(slot + 0x7F);
        if (group != 6) {
            for (std::int32_t slot = 0; slot < 4; slot++) {
                spawn_handle(slot + 0x7F);
                send_event_3(slot + 0x7F);
            }
        } else {
            spawn_handle(0x83);
            send_event_3(0x83);
        }
    }
    std::int32_t length = 0;
    std::int32_t widest = 0;
    Vector3 position(220.0f, 168.0f, 0.0f);
    for (std::int32_t entry = 0; entry < 5; entry++) {
        spell = title_spell_groups[group][row][entry];
        if (spell < 0) break;
        std::int32_t kind;
        if (group == 6)
            kind = progress_spell_defaults[spell] == 4 ? 0 : 1;
        else
            kind = progress_spell_defaults[spell] >= 5 ? 4 : progress_spell_defaults[spell];
        if (progress_save_manager_5c6108->fallback_profile()->spells[spell].attempts[0] != 0) {
            entries[kind] = spell;
            strcpy_s(name, sizeof(name), progress_save_manager_5c6108->fallback_profile()->spells[spell].name);
            for (length = std::strlen(name); length < 42; length++)
                name[length] = ' ';
            name[length] = '\0';
            if (selected == entry)
                current_ascii->set_color(0xFFFFFF00);
            else
                current_ascii->set_color(0xFF808080);
            if (progress_save_manager_5c6108->primary_profile()->spells[spell].attempts[0] == 0 &&
                progress_save_manager_5c6108->primary_profile()->spells[spell].attempts[1] == 0) {
                if (selected == entry)
                    current_ascii->set_color(0xFF808040);
                else
                    current_ascii->set_color(0xFF404040);
            }
            current_ascii->set_field_1a1e4(4);
            current_ascii->render_japanese_format(position, " No.%3d  %s", spell + 1, name);
            if (selected == entry &&
                progress_save_manager_5c6108->primary_profile()->spells[spell].attempts[0] == 0 &&
                progress_save_manager_5c6108->primary_profile()->spells[spell].attempts[1] == 0) {
                current_ascii->set_color(0xFFFFFFFF);
                current_ascii->set_field_1a1e4(4);
                // "本編でプレイしてないので選択できません": not yet played in the main game.
                current_ascii->render_japanese_format(Vector3(236.0f, 380.0f, 0.0f),
                    "\x96\x7b\x95\xd2\x82\xc5\x83\x76\x83\x8c\x83\x43\x82\xb5\x82\xc4\x82\xc8\x82\xa2\x82\xcc\x82\xc5\x91\x49\x91\xf0\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
            }
        } else {
            entries[kind] = -1;
            current_ascii->set_color(0xFF404040);
            current_ascii->set_field_1a1e4(4);
            current_ascii->render_japanese_format(position,
                " No.%3d  \x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48",
                spell + 1);
        }
        position.y += 46.0f;
        if (widest < kind) widest = kind;
    }
    current_ascii->reset_style();
    return 0;
}

std::int32_t TitleInf::update_spell_select() {
    std::int32_t row_counts[7] = {3, 3, 4, 4, 4, 7, 13};
    switch (substate) {
    case 0:
        cursor_24.set_count(row_counts[confirmed_selection]);
        cursor_24.clear_exclusions();
        if (!handle_alive(0x25)) spawn_handle(0x25);
        if (!handle_alive(0x56)) spawn_handle(0x56);
        set_substate(1);
        for (std::int32_t row = 0; row < 13 - row_counts[confirmed_selection]; row++)
            send_event(0x56, static_cast<std::int16_t>(32 - row + 7));
        if (native_stage_entry_mode_5c6128 == 5) {
            cursor_24 = title_spell_row;
            title_spell_row = -1;
            send_event_3(0x56);
            send_event(0x56, static_cast<std::int16_t>(cursor_24 + 7));
            send_event(0x56, 6);
            goto finish;
        }
    case 1:
        if (mode_timer.greater_than(10)) {
            set_substate(2);
            send_event_3(0x56);
            interrupt_handle(0x56, static_cast<std::int16_t>(cursor_24 + 7));
        }
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10))
            cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20))
            cursor_24.next();
        if (cursor_24.changed()) {
            process_sound.request_effect(10, 0);
            send_event_3(0x56);
            interrupt_handle(0x56, static_cast<std::int16_t>(cursor_24 + 7));
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            if (!spell_group_attempted(confirmed_selection, cursor_24.current_value())) {
                process_sound.request_effect(16, 0);
                break;
            }
            interrupt_handle(0x56, 6);
            set_substate(3);
            process_sound.request_effect(7, 0);
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(14)) {
        finish:
            set_mode(20);
            selected_row = cursor_24.current_value();
            cursor_24.save();
            interrupt_and_clear_handle(0x25);
            cursor_24 = 0;
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            for (std::int32_t entry = 0; entry < 5; entry++)
                cancel_animation_handle(entry_handles[entry]);
            for (std::int32_t slot = 0; slot < 7; slot++)
                retire_handle(slot + 0x7F);
            interrupt_and_clear_handle(0x25);
            interrupt_and_clear_handle(0x56);
            interrupt_and_clear_handle(0x55);
            set_mode(18);
            cursor_24.restore();
            return 1;
        }
    }
    draw_spell_list(confirmed_selection, cursor_24.current_value(), entry_spells, -1);
    return 1;
}

std::int32_t TitleInf::draw_music_room() {
    switch (substate) {
    case 1:
    case 2: {
        Vector3 position(64.0f, 96.0f, 0.0f);
        current_ascii->set_field_1a1c8(0xFFFFFFFF);
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_field_1a1e4(5);
        for (std::int32_t line = 0;
             line < (mode_timer.greater_than(10) ? 10 : static_cast<std::int32_t>(mode_timer));
             line++) {
            std::int32_t track = scroll_offset + line;
            if (track >= track_count) break;
            if (cursor_24.selected(track))
                current_ascii->set_color(0xFFFFFF00);
            else
                current_ascii->set_color(0xFFB0B0B0);
            if (progress_save_manager_5c6108->metadata().music_heard[track])
                current_ascii->render_japanese_format(position, track_titles[track]);
            else
                current_ascii->render_japanese_format(position,
                    "No.%2d  \x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48",
                    track + 1);
            position.y += 20.0f;
        }
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_color(0xFFFFFFFF);
        position.x = 112.0f;
        position.y = 320.0f;
        current_ascii->set_field_1a1e4(4);
        for (std::int32_t line = 0; line < comment_line_count; line++) {
            if (progress_save_manager_5c6108->metadata().music_heard[selected_track] ||
                spoiler_warning == 0)
                current_ascii->render_japanese_format(position, track_comments[selected_track][line]);
            else
                current_ascii->render_japanese_format(position, title_music_spoiler_warning[line]);
            position.y += 18.0f;
        }
        current_ascii->set_field_1a1c8(0xFFFFFFFF);
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_field_1a1e4(2);
        break;
    }
    }
    return 0;
}

std::int32_t TitleInf::draw_score_entry() {
    switch (substate) {
    case 2: {
        current_ascii->set_field_1a1c8(0xFFFFFFFF);
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_field_1a1e4(4);
        current_ascii->set_alignment(0, 1);
        {   // Character name and stone header.
            current_ascii->render_japanese_format(Vector3(320.0f, 80.0f, 0.0f),
                                                  player_full_names[player_record(0)->field_08_value()]);
            StoneMenuInfo* const stones = stone_menu_info();
            const std::int32_t stone = player_record(0)->field_0c_value();
            current_ascii->render_japanese_format(Vector3(320.0f, 96.0f, 0.0f), stones->stone_name(stone));
            current_ascii->reset_style();
        }
        Vector3 position(56.0f, 160.0f, 0.0f);
        const std::int32_t difficulty = session.mode();
        current_ascii->set_shadow(1);
        for (std::int32_t rank = 0; rank < 10; rank++) {
            if (name_entered != 0) {
                const std::int32_t blue = 255 - rank * 16;
                current_ascii->set_color(blue | 0xFFFFFF00);
            } else if (cursor_24.current_value() != rank) {
                current_ascii->set_color(0xFF808040);
            } else {
                current_ascii->set_color(0xFFFFFFFF);
            }
            ProgressScore* const score = &progress_save_manager_5c6108
                ->profile(session.primary_profile_kind(), session.primary_character_index())
                ->scores[difficulty][rank];
            if (score->timestamp != 0) {
                std::tm parts;
                localtime_s(&parts, &score->timestamp);
                current_ascii->render_format(
                    position, "%2d  %s  %9llu%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%", rank + 1,
                    score->name, score->score, score->continues, parts.tm_year + 1900,
                    parts.tm_mon + 1, parts.tm_mday, parts.tm_hour, parts.tm_min,
                    stage_names[score->stage], score->slowdown);
            } else {
                current_ascii->render_format(
                    position, "%2d  %s  %9llu%d  ----/--/-- --:--  Stage -  ---%%", rank + 1,
                    score->name, score->score, score->continues, score->slowdown);
            }
            position.y += 18.0f;
        }
        if (!name_entered) {
            const std::int32_t character_count = std::strlen(name_entry_characters);
            Vector3 name_position(92.0f, cursor_24.current_value() * 18.0f + 160.0f, 0.0f);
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
            current_ascii->set_shadow(0);
        }
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::draw_player_data() {
    switch (substate) {
    case 2: {
        current_ascii->set_field_1a1c8(0xFFFFFFFF);
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_field_1a1e4(4);
        current_ascii->set_alignment(0, 1);
        {   // Character name and stone header.
            current_ascii->render_japanese_format(Vector3(320.0f, 80.0f, 0.0f),
                                                  player_full_names[cursor_24 / 8]);
            StoneMenuInfo* const stones = stone_menu_info();
            const std::int32_t stone = cursor_24 % 8;
            current_ascii->render_japanese_format(Vector3(320.0f, 96.0f, 0.0f), stones->stone_name(stone));
            current_ascii->reset_style();
        }
        Vector3 position(48.0f, 176.0f, 0.0f);
        const std::int32_t difficulty = cursor_bc.current_value();
        ProgressProfile* const profile =
            progress_save_manager_5c6108->profile(cursor_24 / 8, cursor_24 % 8);
        if (show_spells == 0) {
            current_ascii->set_shadow(1);
            if (cursor_108.current_value() == 0) {
                for (std::int32_t rank = 0; rank < 10; rank++) {
                    const std::int32_t blue = 255 - rank * 16;
                    current_ascii->set_color(blue | 0xFFFFFF00);
                    ProgressScore* const score = &profile->scores[difficulty][rank];
                    if (score->timestamp != 0) {
                        std::tm parts;
                        localtime_s(&parts, &score->timestamp);
                        current_ascii->render_format(
                            position, "%2d  %s  %9llu%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%",
                            rank + 1, score->name, score->score, score->continues,
                            parts.tm_year + 1900, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour,
                            parts.tm_min, stage_names[score->stage], score->slowdown);
                    } else {
                        current_ascii->render_format(
                            position, "%2d  %s  %9llu%d  ----/--/-- --:--  Stage -  ---%%", rank + 1,
                            score->name, score->score, score->continues, score->slowdown);
                    }
                    position.y += 18.0f;
                }
            }
        } else {
            std::int32_t spell = 0;
            std::int32_t count = 0;
            while (count < cursor_108.current_value() * 10) {
                if (progress_spell_defaults[spell] == cursor_bc.current_value()) count++;
                spell++;
            }
            const char* digits[10] = {"\x82\x4f", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
                                      "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58"};
            current_ascii->set_field_1a1c8(0xFFFFFFFF);
            current_ascii->set_shadow_color(0xFF000000);
            current_ascii->set_field_1a1e4(4);
            current_ascii->set_alignment(0, 1);
            position.x = 256.0f;
            for (std::int32_t row = 0; row < 10; row++) {
                const std::int32_t blue = 255 - row * 16;
                current_ascii->set_field_1a1c8(blue | 0xFFFFFF00);
                while (spell < 113 && progress_spell_defaults[spell] != cursor_bc.current_value())
                    spell++;
                if (spell >= 113) break;
                if (progress_save_manager_5c6108->fallback_profile()->spells[spell].attempts[0] != 0) {
                    char name[165];
                    strcpy_s(name, sizeof(name),
                             progress_save_manager_5c6108->fallback_profile()->spells[spell].name);
                    for (count = std::strlen(name); count < 42; count += 2)
                        strcpy_s(&name[count], sizeof(name) - count, "\x81\x40");
                    name[count] = '\0';
                    current_ascii->render_japanese_format(
                        position, "No.%s%s%s   %s",
                        (spell + 1) / 100 ? digits[(spell + 1) / 100] : "\x81\x40",
                        (spell + 1) / 10 % 10 == 0 && (spell + 1) / 100 == 0
                            ? "\x81\x40" : digits[(spell + 1) / 10 % 10],
                        digits[(spell + 1) % 10], name);
                    if (mode_timer.at_least(row)) {
                        current_ascii->render_japanese_format(
                            Vector3(position.x + 300.0f, position.y, 0.0f), "%4d/%4d",
                            profile->spells[spell].captures[0], profile->spells[spell].attempts[0]);
                    }
                } else {
                    current_ascii->render_japanese_format(
                        position,
                        "No.%s%s%s   \x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48",
                        (spell + 1) / 100 ? digits[(spell + 1) / 100] : "\x81\x40",
                        (spell + 1) / 10 % 10 == 0 && (spell + 1) / 100 == 0
                            ? "\x81\x40" : digits[(spell + 1) / 10 % 10],
                        digits[(spell + 1) % 10], profile->spells[spell].captures[0],
                        profile->spells[spell].attempts[0]);
                    if (mode_timer.at_least(row)) {
                        current_ascii->render_japanese_format(
                            Vector3(position.x + 300.0f, position.y, 0.0f), "%4d/%4d",
                            profile->spells[spell].captures[0], profile->spells[spell].attempts[0]);
                    }
                }
                spell++;
                position.y += 18.0f;
            }
        }
        current_ascii->set_color(0xFFFFFFFF);
        position.x = 328.0f;
        position.y = 378.0f;
        current_ascii->render_format(position, "    %5d", profile->field_76a8);
        position.y += 18.0f;
        const std::uint64_t seconds = profile->statistics.play_time / 100;
        const std::uint64_t minutes = seconds / 60;
        const std::uint64_t hours = minutes / 60;
        current_ascii->render_format(position, "%3lld:%.2lld:%.2lld", hours, minutes % 60, seconds % 60);
        position.y += 18.0f;
        current_ascii->render_format(position, "    %5d", profile->statistics.first[difficulty]);
        position.y += 18.0f;
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::draw_main_menu() {
    switch (substate) {
    case 2:
    case 3:
    case 4: {
        Vector3 position(186.0f, 230.0f, 0.0f);
        Vector3 saved;
        current_ascii->set_font(7);
        current_ascii->set_alignment(0, 1);
        current_ascii->set_shadow(0);
        for (std::int32_t entry = 0; entry < 10; entry++) {
            saved = position;
            style_menu_entry(&position, entry, &cursor_24, flash_timer, shake_timer);
            current_ascii->render_format(position, title_menu_labels[entry]);
            position = saved;
            position.y += 23.0f;
        }
        current_ascii->set_alignment(1, 1);
        current_ascii->set_font(0);
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow_color(0xFF000000);
        break;
    }
    }
    return 0;
}

std::int32_t TitleInf::draw_achievements() {
    switch (substate) {
    case 1: {
        Vector3 position(130.0f, 120.0f, 0.0f);
        Vector3 row_start;
        current_ascii->set_font(4);
        current_ascii->set_shadow(1);
        row_start = position;
        for (std::int32_t trophy = 0; trophy < 41; trophy++) {
            if (cursor_24.selected(trophy))
                current_ascii->set_color(0xFFFFFFFF);
            else
                current_ascii->set_color(0xFF707070);
            if (progress_save_manager_5c6108->trophy_unlocked(trophy))
                current_ascii->render_number(position, trophy + 1, 2, ' ');
            else
                current_ascii->render_text(position, "--");
            if (trophy % 10 == 9) {
                position.x = row_start.x;
                position.y += 34.0f;
            } else {
                position.x += 38.0f;
            }
        }
        current_ascii->set_font(0);
        current_ascii->set_shadow(0);
        const std::int32_t unlocked = progress_save_manager_5c6108->trophy_unlocked(selected_trophy) ? 1 : 0;
        current_ascii->set_field_1a1c8(0xFFFFFFFF);
        if (unlocked)
            current_ascii->set_color(0xFFFFFFFF);
        else
            current_ascii->set_color(0xFF808080);
        current_ascii->set_shadow_color(0xFF000000);
        current_ascii->set_field_1a1e4(5);
        current_ascii->set_alignment(0, 1);
        if (unlocked)
            current_ascii->render_japanese_format(Vector3(320.0f, 340.0f, 0.0f), "%s",
                                                  trophy_text::title(selected_trophy));
        else
            current_ascii->render_japanese_format(Vector3(320.0f, 340.0f, 0.0f), "\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48");
        current_ascii->render_japanese_format(Vector3(320.0f, 370.0f, 0.0f), "%s",
                                              trophy_text::line(selected_trophy, unlocked, 0));
        current_ascii->render_japanese_format(Vector3(320.0f, 400.0f, 0.0f), "%s",
                                              trophy_text::line(selected_trophy, unlocked, 1));
        current_ascii->render_japanese_format(Vector3(320.0f, 430.0f, 0.0f), "%s",
                                              trophy_text::line(selected_trophy, unlocked, 2));
        current_ascii->reset_style();
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::draw_replay_list() {
    switch (substate) {
    case 2: {
        Vector3 position(32.0f, 80.0f, 0.0f);
        current_ascii->set_shadow(1);
        for (std::int32_t slot = cursor_108.current_value() * 25;
             slot < cursor_108.current_value() * 25 + 25; slot++) {
            if (cursor_24.selected(slot % 25))
                current_ascii->set_color(0xFFFFFF00);
            else
                current_ascii->set_color(0xFF808080);
            if (replay_records[slot] != nullptr) {
                ReplayInfo* const info = replay_records[slot]->info();
                std::tm parts{};
                localtime_s(&parts, &info->timestamp);
                if (cursor_108.current_value() == 0) {
                    if (!info->spell_practice) {
                        current_ascii->render_format(
                            position, title_replay_formats[0], slot + 1, info->name,
                            parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour,
                            parts.tm_min, player_names[info->character], shot_names[info->shot[0]],
                            difficulty_names[info->difficulty], stage_short_names[info->stage],
                            info->slowdown);
                    } else {
                        current_ascii->render_format(
                            position, title_replay_formats[4], slot + 1, info->name,
                            parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour,
                            parts.tm_min, player_names[info->character], shot_names[info->shot[0]],
                            info->spell + 1, info->slowdown);
                    }
                } else {
                    current_ascii->render_format(
                        position, title_replay_formats[2], replay_records[slot]->version_text(),
                        info->name, parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday,
                        parts.tm_hour, parts.tm_min, player_names[info->character],
                        shot_names[info->shot[0]], difficulty_names[info->difficulty],
                        stage_short_names[info->stage], info->slowdown);
                }
            } else {
                current_ascii->render_format(
                    position, title_replay_formats[cursor_108.current_value() == 0 ? 1 : 3], slot + 1);
            }
            position.y += 15.0f;
        }
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        break;
    }
    case 4: {
        Vector3 position(32.0f, 80.0f, 0.0f);
        ReplayInfo* const info = replay_records[replay_slot]->info();
        if (mode_timer.less_than(10)) {
            position.y = static_cast<float>(replay_slot % 25 * 15) * (10.0f - mode_timer.fraction()) /
                             10.0f + 80.0f;
        }
        current_ascii->set_shadow(1);
        {   // The selected replay's summary row.
            std::tm parts{};
            localtime_s(&parts, &info->timestamp);
            if (cursor_108.current_value() == 0) {
                if (!info->spell_practice) {
                    current_ascii->render_format(
                        position, title_replay_formats[0], replay_slot + 1, info->name,
                        parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour, parts.tm_min,
                        player_names[info->character], shot_names[info->shot[0]],
                        difficulty_names[info->difficulty], stage_short_names[info->stage],
                        info->slowdown);
                } else {
                    current_ascii->render_format(
                        position, title_replay_formats[4], replay_slot + 1, info->name,
                        parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour, parts.tm_min,
                        player_names[info->character], shot_names[info->shot[0]], info->spell + 1,
                        info->slowdown);
                }
            } else {
                current_ascii->render_format(
                    position, title_replay_formats[2], replay_records[replay_slot]->version_text(),
                    info->name, parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday, parts.tm_hour,
                    parts.tm_min, player_names[info->character], shot_names[info->shot[0]],
                    difficulty_names[info->difficulty], stage_short_names[info->stage], info->slowdown);
            }
        }
        if (mode_timer.at_least(10)) {
            position.x = 220.0f;
            position.y = 128.0f;
            for (std::int32_t stage = 1; stage < 8; stage++) {
                if (cursor_24.selected(stage - 1))
                    current_ascii->set_color(0xFFFFFF00);
                else
                    current_ascii->set_color(0xFF808080);
                if (!replay_records[replay_slot]->stage(stage)) {
                    current_ascii->render_format(position, "%s  ---------", stage_names[stage]);
                } else if (stage < 7 && replay_records[replay_slot]->stage(stage + 1)) {
                    ReplayStageState* const next = replay_records[replay_slot]->stage(stage + 1);
                    current_ascii->render_format(position, "%s  %8llu%d", stage_names[stage],
                                                 next->table.score(),
                                                 next->table.clamped_continue_count());
                } else if (replay_records[replay_slot]->stage(stage)) {
                    current_ascii->render_format(position, "%s  %8llu%d", stage_names[stage],
                                                 info->score, info->continues);
                }
                position.y += 18.0f;
            }
        }
        current_ascii->set_color(0xFFFFFFFF);
        current_ascii->set_shadow(0);
        break;
    }
    }
    return 1;
}

std::int32_t TitleInf::update_music_room() {
    switch (substate) {
    case 0:
        if (handle_390 == 0)
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        spawn_handle(0x28);
        music_loaded = false;
        {
            auto& loader = music_loader;
            loader.start(this, &TitleInf::load_music_room, static_cast<void*>(nullptr));
        }
        comment_line_count = 0;
        selected_track = 0;
        spoiler_warning = 0;
        set_substate(1);
    case 1:
        mode_timer = -1;
        if (music_loaded)
            substate = 2;
        else
            return 1;
        break;
    case 2:
        cursor_24.snapshot();
        if (spoiler_warning == 0) {
            if (TITLE_INPUT(repeated_or_pressed, 0x10))
                cursor_24.prev();
            if (TITLE_INPUT(repeated_or_pressed, 0x20))
                cursor_24.next();
            if (cursor_24.changed()) {
                std::int32_t scrolled = 0;
                process_sound.request_effect(10, 0);
                if (cursor_24.current_value() < scroll_offset) {
                    scroll_offset = cursor_24.current_value();
                    scrolled = 1;
                } else if (cursor_24.current_value() >= scroll_offset + 10) {
                    scroll_offset = cursor_24.current_value() - 9;
                    scrolled = 1;
                }
            }
        } else {
            if (TITLE_INPUT(repeated_or_pressed, 0x10) || TITLE_INPUT(repeated_or_pressed, 0x20) ||
                TITLE_INPUT(repeated_or_pressed, 0x106)) {
                selected_track = previous_track;
                comment_line_count = 0;
                process_graphics.preload_stage_music(0, track_files[selected_track]);
                process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
                spoiler_warning = 0;
            }
        }
        if (comment_line_count < 8) comment_line_count++;
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            for (std::int32_t line = 0; line < 8; line++)
                comment_handles[line].interrupt(3);
            previous_track = selected_track;
            selected_track = cursor_24.current_value();
            comment_line_count = 0;
            if (progress_save_manager_5c6108->metadata().music_heard[selected_track] ||
                spoiler_warning != 0) {
                process_graphics.preload_stage_music(0, track_files[cursor_24.current_value()]);
                process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
                spoiler_warning = 0;
            } else {
                process_graphics.stop_background_music();
                spoiler_warning = 1;
            }
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            for (std::int32_t track = 0; track < track_count; track++)
                cancel_animation_handle(track_handles[track]);
            for (std::int32_t line = 0; line < 8; line++)
                cancel_animation_handle(comment_handles[line]);
            process_sound.request_effect(9, 0);
            set_substate(3);
            break;
        }
        break;
    case 3:
        if (mode_timer.at_least(10)) {
            interrupt_and_clear_handle(0x28);
            cancel_animation_handle(handle_390);
            handle_390 = 0;
            set_mode(1);
            process_graphics.preload_stage_music(0, "th20_01");
            process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
            cursor_24.restore();
        }
    }
    return 0;
}

std::int32_t TitleInf::update_practice_select() {
    switch (substate) {
    case 0:
        cursor_24.set_count(6);
        cursor_24 = title_last_selection;
        spawn_handle(0x2B);
        set_substate(1);
        if (native_stage_entry_mode_5c6128 == 4)
            native_stage_entry_mode_5c6128 = 1;
    case 1:
        if (mode_timer.greater_than(10))
            set_substate(2);
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10))
            cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20))
            cursor_24.next();
        if (cursor_24.changed())
            process_sound.request_effect(10, 0);
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            title_last_selection = cursor_24.current_value();
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            if (!progress_save_manager_5c6108->primary_profile()
                     ->practice[session.mode()][cursor_24.current_value()].available()) {
                process_sound.request_effect(16, 0);
                break;
            } else {
                set_substate(3);
                process_sound.request_effect(7, 0);
                process_sound.request_effect(50, 0);
            }
            title_last_selection = cursor_24.current_value();
            std::int32_t stage = 0;
            session.set_field_74(0);
            if (title_sample_keyboard(title_keyboard_keys) == 0) {
                if (title_keyboard_keys[0x31] & 0x80) stage = 1;
                else if (title_keyboard_keys[0x32] & 0x80) stage = 2;
                else if (title_keyboard_keys[0x33] & 0x80) stage = 3;
                else if (title_keyboard_keys[0x34] & 0x80) stage = 4;
                else if (title_keyboard_keys[0x35] & 0x80) stage = 5;
                else if (title_keyboard_keys[0x36] & 0x80) stage = 6;
                else if (title_keyboard_keys[0x37] & 0x80) stage = 7;
                else if (title_keyboard_keys[0x38] & 0x80) stage = 8;
                else if (title_keyboard_keys[0x39] & 0x80) stage = 9;
            } else {
                if (title_keyboard_keys[2] & 0x80) stage = 1;
                else if (title_keyboard_keys[3] & 0x80) stage = 2;
                else if (title_keyboard_keys[4] & 0x80) stage = 3;
                else if (title_keyboard_keys[5] & 0x80) stage = 4;
                else if (title_keyboard_keys[6] & 0x80) stage = 5;
                else if (title_keyboard_keys[7] & 0x80) stage = 6;
                else if (title_keyboard_keys[8] & 0x80) stage = 7;
                else if (title_keyboard_keys[9] & 0x80) stage = 8;
                else if (title_keyboard_keys[10] & 0x80) stage = 9;
            }
            session.set_field_74(stage);
            process_graphics.fade_music(0.05f);
            break;
        }
        break;
    case 3:
        if (!particle_effect_info_for_session_437520(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        if (mode_timer.equals(10)) {
            current_ascii->create_transition_animation(480.0f, 392.0f);
            title_practice_effect =
                particle_effect_info_for_session_437520(0)->spawn_effect_variant(0, nullptr, nullptr);
            title_practice_effect.interrupt_plus_7(0);
        }
        if (mode_timer.at_least(40)) {
            cursor_24.save();
            set_mode(2);
            session.set_stage(cursor_24.current_value() + 1);
            native_starting_mode_5afcfc = -1;
            process_graphics.set_next_scene_4be250(7);
            native_stage_entry_mode_5c6128 = 4;
            title_last_selection = cursor_24.current_value();
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(0x2B);
            set_mode(7);
            cursor_24.restore();
        }
    }
    return 1;
}

std::int32_t TitleInf::update_spell_practice() {
    switch (substate) {
    case 0:
        cursor_24.set_count(5);
        cursor_24 = 0;
        if (title_spell_selection >= 0) {
            cursor_24 = title_spell_selection;
            title_spell_selection = -1;
        }
        native_stage_entry_mode_5c6128 = 1;
        select_entry(cursor_24.current_value());
        set_substate(1);
    case 1:
        if (mode_timer.greater_than(10))
            set_substate(2);
        break;
    case 2:
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10))
            cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20))
            cursor_24.next();
        if (cursor_24.changed()) {
            process_sound.request_effect(10, 0);
            select_entry(cursor_24.current_value());
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            set_substate(4);
            process_sound.request_effect(9, 0);
            break;
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            if (progress_save_manager_5c6108->primary_profile()
                        ->spells[entry_spells[cursor_24.current_value()]].attempts[0] == 0 &&
                progress_save_manager_5c6108->primary_profile()
                        ->spells[entry_spells[cursor_24.current_value()]].attempts[1] == 0) {
                process_sound.request_effect(16, 0);
                break;
            }
            entry_handles[cursor_24.current_value()].interrupt(6);
            set_substate(3);
            process_sound.request_effect(7, 0);
            process_graphics.fade_music(0.05f);
            process_sound.request_effect(50, 0);
            break;
        }
        break;
    case 3:
        if (!particle_effect_info_for_session_437520(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        if (mode_timer.equals(10)) {
            current_ascii->create_transition_animation(480.0f, 392.0f);
            title_practice_effect =
                particle_effect_info_for_session_437520(0)->spawn_effect_variant(0, nullptr, nullptr);
            title_practice_effect.interrupt_plus_7(0);
        }
        if (mode_timer.at_least(40)) {
            cursor_24.save();
            set_mode(2);
            session.set_stage(confirmed_selection + 1);
            session.set_practice_spell(entry_spells[cursor_24.current_value()]);
            session.set_mode(progress_spell_defaults[entry_spells[cursor_24.current_value()]]);
            process_graphics.set_next_scene_4be250(7);
            native_stage_entry_mode_5c6128 = 5;
            title_resume_selection = confirmed_selection;
            title_spell_row = selected_row;
            title_spell_selection = cursor_24.current_value();
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            interrupt_and_clear_handle(0x56);
            set_mode(19);
            cursor_24.clear_exclusions();
            cursor_24.restore();
            return 1;
        }
    }
    draw_spell_list(confirmed_selection, selected_row, entry_spells, cursor_24.current_value());
    for (std::int32_t entry = 0; entry < 5; entry++) {
        if (entry_spells[entry] < 0)
            cursor_24.exclude(entry);
    }
    return 1;
}

std::int32_t TitleInf::update_stone_select() {
    std::int32_t slot = session.mode() == 4 ? 0xE : 0xC;
    std::int32_t stone_slot = 13;
    switch (substate) {
    case 0:
        cursor_24.set_count(3);
        spawn_handle(stone_slot);
        for (auto stone : ProgressProfiles::all) {
            if (!progress_save_manager_5c6108->profile_statistic(session.mode(),
                    session.primary_profile_kind(), stone))
                find_child(stone_slot, stone + 0x16).clear_flag0_recursively();
        }
        last_stone = -1;
        last_stone_page = -1;
        if (native_stage_entry_mode_5c6128 == 4 || native_stage_entry_mode_5c6128 == 5) {
            goto confirm;
        }
        stone_menu_info()->transition(0);
        substate = 1;
    case 1:
        if (mode_timer.greater_than(30)) {
            spawn_handle(0x24);
            set_substate(2);
        }
        break;
    case 2:
        if (stone_menu_info()->page() != last_stone_page) {
            last_stone_page = stone_menu_info()->page();
            switch (stone_menu_info()->page()) {
            case 2:
                send_event(stone_slot, static_cast<std::int16_t>(last_stone + 0x25));
                break;
            case 1:
                send_event(stone_slot, static_cast<std::int16_t>(last_stone + 7));
                break;
            case 0:
                send_event_3(stone_slot);
            }
        }
        if (player_record(0)->field_0c_value() != last_stone) {
            send_event_3(stone_slot);
            if (stone_menu_info()->page() != 0 && last_stone > 0)
                send_event(stone_slot, static_cast<std::int16_t>(last_stone + 0x11));
            last_stone = player_record(0)->field_0c_value();
            switch (stone_menu_info()->page()) {
            case 2:
                send_event(stone_slot, static_cast<std::int16_t>(last_stone + 0x25));
                break;
            case 1:
                send_event(stone_slot, static_cast<std::int16_t>(last_stone + 7));
            }
            find_child(slot, player_record(0)->field_08_value() + 6).interrupt_plus_7(last_stone / 2 + 30);
        }
        if (stone_menu_info()->visible_is_3()) {
            set_substate(3);
            break;
        }
        if (!stone_menu_info()->visible_nonzero())
            set_substate(4);
        break;
    case 3:
        if (!particle_effect_info_for_session_437520(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        if (mode_timer.equals(10)) {
            if (!session.field_70_nonzero()) {
                current_ascii->create_transition_animation(480.0f, 392.0f);
                title_practice_effect =
                    particle_effect_info_for_session_437520(0)->spawn_effect_variant(0, nullptr, nullptr);
                title_practice_effect.interrupt_plus_7(0);
                process_graphics.fade_music(0.05f);
            } else {
            confirm:
                find_child(slot, player_record(0)->field_08_value() + 6)
                    .interrupt_plus_7(session.primary_character_index() / 2 + 30);
                cursor_24.save();
                interrupt_and_clear_handle(0x24);
                if (!session.field_70_is_two())
                    set_mode(8);
                else
                    set_mode(18);
            }
        }
        if (mode_timer.at_least(40)) {
            session.set_player_field_0c(cursor_24.current_value());
            title_profile_selection = session.primary_character_index();
            cursor_24.save();
            session.set_practice_spell(-1);
            set_mode(2);
            if (session.mode() < 4)
                session.set_stage(1);
            else
                session.set_stage(7);
            native_starting_mode_5afcfc = -1;
            process_graphics.set_next_scene_4be250(7);
        }
        break;
    case 4:
        if (mode_timer.at_least(6)) {
            for (auto stone : ProgressProfiles::all)
                find_child(stone_slot, stone + 0x16).clear_flag0_recursively();
            title_profile_selection = session.primary_character_index();
            interrupt_and_clear_handle(stone_slot);
            find_child(slot, player_record(0)->field_08_value() + 6)
                .interrupt_plus_7(session.primary_character_index() / 2 + 30);
            interrupt_and_clear_handle(0x24);
            set_mode(6);
            cursor_24.restore();
            progress_save_manager_5c6108->commit();
        }
    }
    return 1;
}

std::int32_t TitleInf::update_options() {
    Vector3 position(140.0f, 80.0f, 0.0f);
    switch (substate) {
    case 0:
        create_option_task(&position);
        substate = 1;
        mode_timer = 0;
        break;
    case 1:
        if (native_scene_task_5c60b8 == nullptr) {
            set_mode(1);
            send_event_2(0);
        }
    }
    return 0;
}

std::int32_t TitleInf::update_help() {
    switch (substate) {
    case 0:
        if (handle_390 == 0)
            handle_390 = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        spawn_handle(0x2D);
        create_help_task();
        substate = 1;
        mode_timer = 0;
        static_cast<NativeTitleHelpTaskView*>(native_scene_task_5c4d24)->set_field_ac_4e6b10(192.0f);
        break;
    case 1:
        if (static_cast<NativeTitleHelpTaskView*>(native_scene_task_5c4d24)->finished_4e6770()) {
            cancel_animation_handle(handle_390);
            handle_390 = 0;
            interrupt_and_clear_handle(0x2D);
            set_mode(1);
            release_scene_task_4217c0(native_scene_task_5c4d24);
        }
    }
    return 0;
}

std::int32_t TitleInf::update_main_menu() {
    switch (substate) {
    case 0:
        cancel_animation_handle(handle_390);
        handle_390 = 0;
        cursor_24.set_count(10);
        cursor_24.set_wrapping(1);
        if (!progress_save_manager_5c6108->any_player_configuration_available())
            cursor_24.exclude(1u);
        if (session.field_70_is_two()) {
            cursor_24 = 3;
            session.set_field_70(0);
        } else if (session.field_70_nonzero()) {
            cursor_24 = 2;
            session.set_field_70(0);
        }
        set_substate(1);
        if (title_flags.first_entry) {
            spawn_handle(0);
            spawn_handle(0x1F);
            title_flags.first_entry = 0;
        } else {
            if (!handle_alive(0)) {
                spawn_handle(0);
                send_event_2(0);
            }
            if (!handle_alive(0x1F)) {
                spawn_handle(0x1F);
                send_event_2(0x1F);
            }
            if (previous_mode != 3)
                send_event_2(0);
            mode_timer = 120;
        }
    case 1:
        if (mode_timer.equals(120) && !handle_474.is_valid())
            handle_474 = animation_file_v->spawn(nullptr, 0, -1, nullptr);
        if (mode_timer.greater_than(130))
            set_substate(2);
        break;
    case 2:
        if (native_scene_task_5c5b38 == nullptr) {
            if (progress_save_manager_5c6108->has_saved_metadata()) {
                const std::uint32_t event = progress_save_manager_5c6108->pop_metadata();
                create_notice(event);
                break;
            }
        } else {
            if (static_cast<NativeTitleNoticeTaskView*>(native_scene_task_5c5b38)->finished_426370())
                release_scene_task_4217c0(native_scene_task_5c5b38);
            else
                break;
        }
        cursor_24.snapshot();
        if (TITLE_INPUT(repeated_or_pressed, 0x10))
            cursor_24.prev();
        if (TITLE_INPUT(repeated_or_pressed, 0x20))
            cursor_24.next();
        if (cursor_24.changed()) {
            process_sound.request_effect(10, 0);
            shake_timer = 8;
        }
        if (TITLE_INPUT(pressed_bits, 0x106)) {
            if (cursor_24.current_value() == 9) {
                goto quit;
            } else {
                process_sound.request_effect(9, 0);
                cursor_24 = 9;
            }
        }
        if (TITLE_INPUT(pressed_bits, 0x80001)) {
            flash_timer = 30;
            switch (cursor_24.current_value()) {
            case 0:
            case 1:
            case 2:
            case 3:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 4:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 5:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 6:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 8:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 7:
                process_sound.request_effect(7, 0);
                interrupt_and_clear_handle(0x1F);
                cancel_animation_handle(handle_474);
                set_substate(4);
                break;
            case 9:
            quit:
                process_sound.request_effect(9, 0);
                set_substate(4);
                break;
            }
        }
        break;
    case 4:
        if (mode_timer.at_least(20)) {
            switch (cursor_24.current_value()) {
            case 0:
                session.set_field_70(0);
                send_event_3(0);
                set_mode(5);
                cursor_24.save();
                cursor_24 = title_saved_difficulty;
                session.set_mode(title_saved_difficulty);
                break;
            case 1:
                session.set_field_70(0);
                send_event_3(0);
                set_mode(5);
                cursor_24.save();
                session.set_mode(4);
                cursor_24 = 0;
                break;
            case 2:
                session.set_field_70(1);
                send_event_3(0);
                cursor_24.save();
                cursor_24 = title_saved_difficulty;
                session.set_mode(title_saved_difficulty);
                set_mode(5);
                break;
            case 3:
                session.set_field_70(2);
                send_event_3(0);
                set_mode(6);
                cursor_24.save();
                cursor_24 = title_next_selection;
                session.set_player_field_08(title_next_selection);
                break;
            case 4:
                send_event_3(0);
                set_mode(12);
                cursor_24.save();
                break;
            case 5:
                send_event_3(0);
                set_mode(10);
                cursor_24.save();
                cursor_24 = 0;
                break;
            case 6:
                send_event_3(0);
                set_mode(14);
                cursor_24.save();
                break;
            case 7:
                send_event_3(0);
                set_mode(3);
                cursor_24.save();
                break;
            case 8:
                send_event_3(0);
                set_mode(17);
                cursor_24.save();
                break;
            case 9:
                set_mode(2);
            }
        }
    }
    return 1;
}

std::int32_t TitleInf::update_frame() {
    if (native_scene_task_5c49e8 != nullptr) {
        if (static_cast<NativeTitleSceneTaskView*>(native_scene_task_5c49e8)->finished_52c730()) {
            release_scene_task_4217c0(native_scene_task_5c49e8);
            process_graphics.preload_stage_music(0, "th20_01");
            process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
        }
        return 1;
    }
    if (mode == 1) {
        session.increment_field_7c();
        if (TITLE_INPUT(current_bits, 0xFFFF))
            session.set_field_7c(0);
        if (session.field_7c_value() >= 1800) {
            session.set_flag5(1);
            session.set_flag6(0);
            strcpy_s(native_replay_filename_5c4b20, 256, title_demo_replays[session.field_80_value()]);
            ReplayRecord* const demo = load_replay(native_replay_filename_5c4b20);
            session.set_field_80((session.field_80_value() + 1) % 4);
            std::int32_t stage = 0;
            for (stage = 0; stage < 8; stage++) {
                if (demo->stage(stage) != nullptr) break;
            }
            session.set_stage(stage);
            process_graphics.set_next_scene_4be250(13);
            ReplayInfo* const info = demo->info();
            session.set_player_field_08(info->character);
            player_record(0)->set_field_0c(info->shot[0]);
            player_record(0)->set_field_14(info->shot[1]);
            player_record(0)->set_field_10(info->shot[2]);
            player_record(0)->set_field_18(info->shot[3]);
            session.set_field_2bc(session.mode());
            session.set_mode(info->difficulty);
            release_scene_task_4217c0(demo);
            native_stage_entry_mode_5c6128 = 1;
            session.set_field_7c(0);
        }
    }
    if (title_flags.restart_music) {
        music_restart_frames++;
        if ((native_stage_entry_mode_5c6128 == 1 && music_restart_frames >= 30) ||
            native_stage_entry_mode_5c6128 != 1) {
            process_graphics.stop_background_music();
            process_sound.clear_queued_track();
            process_graphics.preload_stage_music(0, "th20_01");
            process_graphics.play_front_dialogue_voice_4d9b50(0, 0);
            title_flags.restart_music = 0;
            music_restart_frames = 0;
        }
    }
    switch (mode) {
    case 0: {
        native_screen_stopped_5ba518 = 0;
        native_starting_mode_5afcfc = -1;
        {
            std::random_device device;
            process_bullet_random.seed(device());
            progress_random.seed(device());
            stone_menu_info()->enable();
        }
        process_allocator->release_object(background_mesh);
        background_mesh = nullptr;
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(5, 0);
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(7, 0);
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(2, 0);
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(0, 0);
        current_ascii->clear_loading_animation();
        create_background_mesh();
        if (native_stage_entry_mode_5c6128 == 3) {
            cursor_24.set_count(10);
            cursor_24 = 0;
            cursor_24.save();
            set_mode(15);
            native_stage_entry_mode_5c6128 = 1;
            draw_node->enable();
            goto score_entry;
        }
        if (!session.flag5_value()) {
            title_flags.restart_music = 1;
            music_restart_frames = 0;
        } else {
            title_flags.restart_music = 0;
            session.set_mode(session.field_2bc_value());
        }
        session.set_flag5(0);
        if (native_stage_entry_mode_5c6128 == 0)
            title_flags.first_entry = 1;
        else
            title_flags.first_entry = 0;
        if (native_stage_entry_mode_5c6128 == 0) {
            set_mode(1);
            native_stage_entry_mode_5c6128 = 1;
        } else if (native_stage_entry_mode_5c6128 == 1) {
            if (session.mode() == 4)
                cursor_24 = 1;
            set_mode(1);
            goto main_menu;
        } else if (native_stage_entry_mode_5c6128 == 2) {
            session.set_field_70(0);
            cursor_24.set_count(10);
            cursor_24 = 4;
            cursor_24.save();
            set_mode(12);
            native_stage_entry_mode_5c6128 = 1;
            draw_node->enable();
            goto replay_list;
        } else if (native_stage_entry_mode_5c6128 == 6) {
            session.set_field_70(0);
            cursor_24.set_count(10);
            cursor_24 = 5;
            cursor_24.save();
            cursor_24.set_count(10);
            cursor_24 = 2;
            cursor_24.save();
            session.set_player_field_08(title_saved_character);
            session.set_player_field_0c(title_saved_shot);
            progress_save_manager_5c6108->set_configuration_choice(
                0, player_record(0)->field_08_value(), session.primary_character_index());
            screen_effect_default_425090(9, 30, 0, 0, 0);
            spawn_handle(0);
            send_event_3(0);
            set_mode(23);
            native_stage_entry_mode_5c6128 = 1;
            draw_node->enable();
            goto achievements;
        } else if (native_stage_entry_mode_5c6128 == 5) {
            screen_effect_default_425090(9, 30, 0, 0, 0);
            spawn_handle(0);
            send_event_3(0);
            set_mode(6);
            draw_node->enable();
            goto character_menu;
        } else if (native_stage_entry_mode_5c6128 == 4) {
            screen_effect_default_425090(9, 30, 0, 0, 0);
            spawn_handle(0);
            send_event_3(0);
            set_mode(5);
            draw_node->enable();
            goto difficulty_menu;
        }
    }
    case 1:
    main_menu:
        draw_node->enable();
        update_main_menu();
        break;
    case 3:
        update_options();
        break;
    case 2:
        process_graphics.request_scene(3);
        process_graphics.stop_background_music();
        break;
    case 9:
        process_graphics.stop_background_music();
        break;
    case 5:
    difficulty_menu:
        update_difficulty_menu();
        break;
    case 6:
    character_menu:
        update_character_menu();
        break;
    case 7:
        update_stone_select();
        break;
    case 8:
        update_practice_select();
        break;
    case 14:
        update_music_room();
        break;
    case 18:
        update_resume_menu();
        break;
    case 19:
        update_spell_select();
        break;
    case 20:
        update_spell_practice();
        break;
    case 12:
    replay_list:
        update_replay_list();
        break;
    case 13:
        process_graphics.stop_background_music();
        break;
    case 10:
        update_three_option_menu();
        break;
    case 11:
        update_player_data();
        break;
    case 17:
        update_help();
        break;
    case 15:
    score_entry:
        update_score_entry();
        break;
    case 16:
        update_replay_save();
        break;
    case 23:
    achievements:
        update_achievements();
        break;
    case 24:
        update_unused();
    }
    mode_timer++;
    if (shake_timer.greater_than(0))
        shake_timer--;
    if (flash_timer.greater_than(0))
        flash_timer--;
    return 1;
}

std::int32_t TitleInf::draw_frame() {
    if (native_scene_task_5c49e8 != nullptr) return 1;
    switch (mode) {
    case 1:
        draw_main_menu();
        break;
    case 12:
        draw_replay_list();
        break;
    case 11:
        draw_player_data();
        break;
    case 15:
        draw_score_entry();
        break;
    case 16:
        draw_replay_save();
        break;
    case 8:
        draw_practice_select();
        break;
    case 14:
        draw_music_room();
        break;
    case 19:
    case 20:
        draw_spell_practice();
        break;
    case 23:
        draw_achievements();
        break;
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
