#pragma once
#include "Context.hpp"
#include "PlayerRecord.hpp"
namespace th20 {
// Native low-bit setters preserve the other flags.
struct SessionFlags {
    union {
        std::uint32_t bits;
        struct { std::uint32_t bit0:1, bit1:1, bit2:1, retained:29; } fields;
        struct {
            std::uint32_t retained_low:4, bit4:1, retained_high:27;
        } flag4_fields;
        struct {
            std::uint32_t retained_low:5, bit5:1, bit6:1, retained_high:25;
        } flag56_fields;
    };
};
// Two real PlayerRecord values; alignment supplies the trailing four-byte gap.
struct PlayerTable {
    PlayerRecord players[2];
    std::int32_t difficulty, second_player_enabled, continue_count;
    std::int32_t stage_frames, music_frames, stage, start_stage, chapter;
    std::int32_t unread_index, practice_spell, miss_count, unread_word, unread_load_word;
    std::int32_t bounded_value, bounded_minimum, bounded_maximum, second_unread_index;
    PlayerTable() noexcept;
    bool display_fps() const;
    void reset_for_load();
    void set_mode(std::int32_t value);
    void set_stage(std::int32_t value);
    void set_stage_unclamped(std::int32_t value);
    void advance_stage();
    void restore_stage();
    void set_continue_count(std::int32_t value);
    // Score of the first player record.
    std::uint64_t score();
    void set_stage_frames(std::int32_t value);
    void set_music_frames(std::int32_t value);
    void add_music_frames(std::int32_t value);
    std::int32_t clamped_music_frames();
    void add_stage_frames(std::int32_t value);
    void set_start_stage(std::int32_t value);
    void add_miss_count(std::int32_t amount);
    void set_bounded_minimum(std::int32_t value);
    void set_bounded_maximum(std::int32_t value);
    std::int32_t bounded_minimum_value();
    void set_scaled_bounded_value(float value);
    void add_continue_count(std::int32_t delta);
    std::int32_t clamped_continue_count();
    PlayerRecord& player(std::int32_t index);
    std::int32_t mode();
    std::int32_t clamped_start_stage();
    std::int32_t clamped_second_player_enabled();
    void set_chapter(std::int32_t value);
    std::int32_t clamped_chapter();
    std::int32_t clamped_stage();
    void set_practice_spell(std::int32_t spell);
    std::int32_t clamped_practice_spell();
    std::int32_t clamped_miss_count();
};
// Actual process Session. Native construction and accessors establish every
// subobject below. Original scalar names retain their offsets and uncertainty.
struct Session {
    Context contexts[2];
    std::uint64_t high_score;
    std::int32_t high_score_continues;
    SessionFlags flags;
    std::int32_t practice_mode, practice_lives, credits, title_idle_frames, demo_replay_index;
    PlayerTable table;
    double play_time_start;
    std::int32_t ending_index, saved_difficulty;
    Session() noexcept;
    bool is_spell_practice();
    // Sets +0x70, first resetting the +0x88 member unless the old value is 2.
    void set_practice_mode(std::int32_t value);
    // Stores the spell-practice spell in the +0x88 member (0x0050A7F0).
    void set_practice_spell(std::int32_t spell);
    std::int32_t primary_profile_kind();
    std::int32_t primary_profile_kind_forward();
    std::int32_t primary_character_index();
    void set_stage(std::int32_t value);
    void set_stage_unclamped(std::int32_t value);
    bool is_practice();
    void clear_flag3();
    void capture_load_time();
    void commit_elapsed_play_time();
    std::int32_t clamped_continue_count();
    std::int32_t select_ending();
    std::int32_t credits_value();
    void set_credits(std::int32_t value);
    std::uint32_t flag3_value() const;
    void set_flag3();
    void set_flag2(std::uint32_t value);
    void set_high_score(std::uint64_t value);
    std::uint64_t high_score_value();
    void set_high_score_continues(std::int32_t value);
    std::int32_t high_score_continues_value();
    std::uint64_t current_score();
    void set_primary_score(std::uint32_t value);
    void set_mode(std::int32_t value);
    void set_continue_count(std::int32_t value);
    void set_start_stage(std::int32_t value);
    std::int32_t flag5_value() const;
    std::uint32_t flag2_value() const;
    std::uint32_t flag4_value() const;
    void set_flag4(std::uint32_t value);
    std::uint32_t flag0_value() const;
    void add_score(std::uint32_t amount);
    void increment_continue_count();
    void set_flag0(std::uint32_t value);
    void set_flag1(std::uint32_t value);
    Context& context(std::int32_t index);
    PlayerTable& player_table();
    std::int32_t mode();
    std::int32_t clamped_chapter();
    std::int32_t clamped_stage();
    std::int32_t clamped_practice_spell();
    // Title-state accessors used by the title update.
    std::int32_t title_idle_frames_value();
    void increment_title_idle_frames();
    void set_title_idle_frames(std::int32_t value);
    std::int32_t demo_replay_index_value();
    void set_demo_replay_index(std::int32_t value);
    std::int32_t saved_difficulty_value();
    void set_saved_difficulty(std::int32_t value);
    void set_practice_lives(std::int32_t value);
    void set_flag5(std::uint32_t value);
    void set_flag6(std::uint32_t value);
    // Forward to the primary context's PlayerRecord.
    void set_primary_character(std::int32_t value);
    void set_primary_main_stone(std::int32_t value);
};
extern Session session;
PlayerTable& player_table();
PlayerRecord* player_record(std::int32_t index);
EnemyCtrlInf* enemy_controller(std::int32_t index);
static_assert(sizeof(PlayerTable) == 0x228);
static_assert(offsetof(PlayerTable,difficulty) == 0x1e0);
static_assert(offsetof(PlayerTable,second_unread_index) == 0x220);
#if defined(_M_IX86)
static_assert(sizeof(Session) == 0x2c0);
static_assert(offsetof(Session,high_score) == 0x60);
static_assert(offsetof(Session,flags) == 0x6c);
static_assert(offsetof(PlayerTable,chapter) == 0x1fc);
static_assert(offsetof(Session,table) == 0x88);
static_assert(offsetof(Session,play_time_start) == 0x2b0);
#endif
}
