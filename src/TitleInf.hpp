#pragma once
// Native TitleInf from game/title.cpp: the title-screen task (0x5978 bytes,
// vtable 0x574FBC). Only the members its reconstructed methods use are typed;
// the remaining storage is kept as unreviewed bytes.
#include "AnimationHandle.hpp"
#include "Angle.hpp"
#include "Cursor.hpp"
#include "Worker.hpp"
#include <atomic>
#include "ReplayRecords.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include "TitleFlags.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace th20 {
class RenderMeshInf;

class SprtGroupInf;

struct TitleWaveColor {
    std::int32_t blue, green, red, alpha;
    TitleWaveColor() : blue(0), green(0), red(0), alpha(0) {}
    void operator=(std::uint32_t packed);
};
static_assert(sizeof(TitleWaveColor) == 16);

// Two independently constructed four-word values, with roles still open.
struct TitleQuadWords {
    std::int32_t first, second, third, fourth;
    TitleQuadWords() : first(0), second(0), third(0), fourth(0) {}
};

} // namespace th20

class TitleInf : public th20::TaskInf {
public:
    th20::SprtGroupInf* animation_file;
    th20::SprtGroupInf* animation_file_v;
    std::int32_t mode;
    std::int32_t previous_mode;
    std::int32_t substate;
    // Four menu cursors, constructed in order by Cursor::Cursor (0x004AEF00).
    th20::Cursor menu_cursor, unused_cursor, difficulty_cursor, page_cursor;
    th20::Timer mode_timer;
    std::array<th20::SprtID, 139> handles;
    th20::SprtID submenu_animation;
    std::array<th20::SprtID, 16> entry_handles;
    // Music room: the track-title and comment-line animations.
    std::array<th20::SprtID, 32> track_handles;
    std::array<th20::SprtID, 8> comment_handles;
    // Main-menu demo animation spawned after 120 idle frames.
    th20::SprtID demo_animation;
    // Set by the music-room loader task when the track list is ready.
    std::atomic<bool> music_loaded;
    std::uint8_t padding_after_music_loaded[0x3];
    // Music room: track and comment-line counts, the selected track, the
    // spoiler-warning flag, then the loaded titles and comments.
    std::int32_t track_count;
    std::int32_t comment_line_count;
    std::int32_t selected_track;
    std::int32_t previous_track;
    std::int32_t spoiler_warning;
    char track_files[32][0x40];
    char track_titles[32][0x42];
    char track_comments[32][8][0x42];
    std::int32_t scroll_offset;
    // Replay-name entry: the typed name, its length and the character cursor.
    char replay_name[10];
    std::int32_t replay_name_length;
    // Set once the score-entry name is confirmed.
    std::int32_t name_entered;
    th20::Cursor name_cursor;
    std::int32_t unread_replay_list_word;
    std::int32_t replay_slot;
    std::int32_t replay_start_stage;
    std::array<th20::ReplayRecord*, 100> replay_records;
    // Frames since the title music restart was armed, and the title state flags.
    std::int32_t music_restart_frames;
    th20::TitleFlags title_flags;
    std::int32_t confirmed_selection;
    // Spell-select row saved when a row is confirmed.
    std::int32_t selected_row;
    std::int32_t unread_word;
    // Spell-default indices for the five entries; negative means unused.
    std::int32_t entry_spells[5];
    // Player-data view: nonzero shows spell records instead of scores.
    std::int32_t show_spells;
    // Age and selected title for the achievement view.
    std::int32_t trophy_display_frames;
    std::int32_t selected_trophy;
    // Main-menu confirm effects: the shake step and the flash count.
    th20::Timer shake_timer;
    th20::Timer flash_timer;
    // Background mesh and the diagonal wave that moves across it.
    th20::RenderMeshInf* background_mesh;
    th20::Angle wave_angle;
    float wave_position;
    th20::TitleWaveColor wave_color;
    th20::TitleQuadWords unread_words_after_wave, unread_words_before_stone;
    // Stone-select state: the last shown stone and stone-menu page.
    std::int32_t last_stone;
    std::int32_t last_stone_page;
    // Shared title startup and music-room loader.
    th20::Worker music_loader;

    TitleInf();
    ~TitleInf() override;
    void enable() override;
    virtual std::int32_t object_size();
    std::int32_t update_frame();
    std::int32_t draw_frame();
    // Registers the callbacks and loads title.anm and title_v.anm.
    std::int32_t load();
    // Highlights entry SELECTED and dims the other four.
    std::int32_t select_entry(std::int32_t selected);
    // True when any spell of a title group has been attempted.
    std::int32_t spell_group_attempted(std::int32_t group, std::int32_t row);
    // Draws the six practice-stage rows and their best scores.
    std::int32_t draw_practice_select();
    // Draws the five spell-practice entries with their capture records.
    std::int32_t draw_spell_practice();
    // Draws the replay slots (substate 2) or the replay-name entry (substate 3).
    std::int32_t draw_replay_save();
    // Three-option menu: enters on substate 0, confirms to mode 11 or 23.
    std::int32_t update_three_option_menu();
    // Seven-entry menu that can resume a saved selection; confirms to mode 19.
    std::int32_t update_resume_menu();
    // Difficulty menu (four entries, or the single extra entry in modes 4+).
    std::int32_t update_difficulty_menu();
    // Character menu (two characters; the extra mode keeps only configured ones).
    std::int32_t update_character_menu();
    // Moves the diagonal wave across the background mesh and recolors it.
    void update_background_wave();
    // Draws the spells of a title group row and records each entry's spell
    // (-1 when not yet attempted, -2 when unused) by its kind.
    std::int32_t draw_spell_list(std::int32_t group, std::int32_t row, std::int32_t* entries,
                                 std::int32_t selected);
    // Spell-practice row menu: confirms to mode 20, cancels to mode 18.
    std::int32_t update_spell_select();
    // Draws the visible music-room tracks and the selected track's comment.
    std::int32_t draw_music_room();
    // Draws the score ranking and, until a name is entered, the name grid.
    std::int32_t draw_score_entry();
    // Draws the player-data view: a character's scores or spell records and totals.
    std::int32_t draw_player_data();
    // Mode 1, 12 and 23 draws dispatched by draw_frame.
    std::int32_t draw_main_menu();
    std::int32_t draw_replay_list();
    std::int32_t draw_achievements();
    // Update substates dispatched by update_frame.
    std::int32_t update_main_menu();
    std::int32_t update_options();
    std::int32_t update_stone_select();
    std::int32_t update_practice_select();
    std::int32_t update_music_room();
    std::int32_t update_spell_practice();
    std::int32_t update_help();
    std::int32_t update_replay_list();
    void scan_replay_files();
    // Pending menu updates, bound by address in update_frame.
    std::int32_t update_player_data();
    std::int32_t update_score_entry();
    std::int32_t update_replay_save();
    std::int32_t update_achievements();
    // Mode 24 has no work; the native call target is a folded `return 0` body.
    std::int32_t update_unused();
    // Loads the music-room titles and comments on the loader thread.
    std::int32_t load_music_room(void* argument);
    // Creates the background th20::RenderMeshInf (game/title.cpp:5302).
    void create_background_mesh();

    void set_mode(std::int32_t next);
    void set_substate(std::int32_t next);
    void spawn_handle(std::int32_t slot);
    void interrupt_and_clear_handle(std::int32_t slot);
    void interrupt_handle(std::int32_t slot, std::int32_t event);
    void retire_handle(std::int32_t slot);
    void send_event_2(std::int32_t slot);
    void send_event_3(std::int32_t slot);
    void send_event(std::int32_t slot, std::int32_t event);
    std::int32_t handle_alive(std::int32_t slot);
    th20::SprtID find_child(std::int32_t slot, std::int32_t identifier);
    void release_title_file();
};

namespace th20 {
using TitleInf = ::TitleInf;
extern TitleInf* current_title;
TitleInf* create_title();

#if defined(_M_IX86)
static_assert(offsetof(TitleInf, animation_file) == 0x10);
static_assert(offsetof(TitleInf, mode) == 0x18);
static_assert(offsetof(TitleInf, previous_mode) == 0x1C);
static_assert(offsetof(TitleInf, substate) == 0x20);
static_assert(offsetof(TitleInf, menu_cursor) == 0x24);
static_assert(offsetof(TitleInf, page_cursor) == 0x108);
static_assert(offsetof(TitleInf, mode_timer) == 0x154);
static_assert(offsetof(TitleInf, handles) == 0x164);
static_assert(offsetof(TitleInf, entry_handles) == 0x394);
static_assert(offsetof(TitleInf, replay_name) == 0x56D4);
static_assert(offsetof(TitleInf, name_cursor) == 0x56E8);
static_assert(offsetof(TitleInf, replay_records) == 0x5740);
static_assert(offsetof(TitleInf, confirmed_selection) == 0x58D8);
static_assert(offsetof(TitleInf, entry_spells) == 0x58E4);
static_assert(offsetof(TitleInf, track_handles) == 0x3D4);
static_assert(offsetof(TitleInf, music_loaded) == 0x478);
static_assert(offsetof(TitleInf, music_loader) == 0x5968);
static_assert(offsetof(TitleInf, demo_animation) == 0x474);
static_assert(offsetof(TitleInf, track_count) == 0x47C);
static_assert(offsetof(TitleInf, track_titles) == 0xC90);
static_assert(offsetof(TitleInf, scroll_offset) == 0x56D0);
static_assert(offsetof(TitleInf, trophy_display_frames) == 0x58FC);
static_assert(offsetof(TitleInf, selected_trophy) == 0x5900);
static_assert(offsetof(TitleInf, shake_timer) == 0x5904);
static_assert(offsetof(TitleInf, background_mesh) == 0x5924);
static_assert(offsetof(TitleInf, wave_color) + offsetof(TitleWaveColor, alpha) == 0x593C);
static_assert(sizeof(TitleInf) == 0x5978);
#endif

// FunctionChain callbacks registered for the title task.
std::int32_t __cdecl title_update_callback(void* title);
std::int32_t __cdecl title_draw_callback(void* title);
// Samples the keyboard into STATE (256 bytes); returns 0 while keyboard input is off.
std::int32_t __cdecl title_sample_keyboard(std::uint8_t* state);

} // namespace th20
