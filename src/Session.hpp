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
    std::int32_t field_1e0, field_1e4, continue_count;
    std::int32_t field_1ec, field_1f0, field_1f4, field_1f8, field_1fc;
    std::int32_t field_200, field_204, field_208, field_20c, field_210;
    std::int32_t field_214, field_218, field_21c, field_220;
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
    void set_field_1ec(std::int32_t value);
    void set_field_1f0(std::int32_t value);
    void add_field_1f0(std::int32_t value);
    std::int32_t clamped_field_1f0();
    void add_field_1ec(std::int32_t value);
    void set_field_1f8(std::int32_t value);
    void add_field_208_clamped(std::int32_t amount);
    void set_field_218(std::int32_t value);
    void set_field_21c(std::int32_t value);
    std::int32_t field_218_value();
    void set_scaled_field_214(float value);
    void add_continue_count(std::int32_t delta);
    std::int32_t clamped_continue_count();
    PlayerRecord& player(std::int32_t index);
    std::int32_t mode();
    std::int32_t clamped_field_1f8();
    std::int32_t clamped_field_1e4();
    void set_field_1fc(std::int32_t value);
    std::int32_t clamped_field_1fc();
    std::int32_t clamped_field_1f4();
    void set_practice_spell(std::int32_t spell);
    std::int32_t clamped_field_204();
    std::int32_t clamped_field_208();
};
// Actual process Session. Native construction and accessors establish every
// subobject below. Original scalar names retain their offsets and uncertainty.
struct Session {
    Context contexts[2];
    std::uint64_t field_60;
    std::int32_t field_68;
    SessionFlags flags;
    std::int32_t field_70, field_74, field_78, field_7c, field_80;
    PlayerTable table;
    double field_2b0;
    std::int32_t field_2b8, field_2bc;
    Session() noexcept;
    bool field_70_is_two();
    // Sets +0x70, first resetting the +0x88 member unless the old value is 2.
    void set_field_70(std::int32_t value);
    // Stores the spell-practice spell in the +0x88 member (0x0050A7F0).
    void set_practice_spell(std::int32_t spell);
    std::int32_t primary_profile_kind();
    std::int32_t primary_profile_kind_forward();
    std::int32_t primary_character_index();
    void set_stage(std::int32_t value);
    void set_stage_unclamped(std::int32_t value);
    bool field_70_nonzero();
    void clear_flag3();
    void capture_load_time();
    void commit_elapsed_play_time();
    std::int32_t clamped_continue_count();
    std::int32_t select_ending();
    std::int32_t result_counter();
    void set_result_counter(std::int32_t value);
    std::uint32_t flag3_value() const;
    void set_flag3();
    void set_flag2(std::uint32_t value);
    void set_field_60(std::uint64_t value);
    std::uint64_t field_60_value();
    void set_field_68(std::int32_t value);
    std::int32_t field_68_value();
    std::uint64_t current_score();
    void set_primary_score(std::uint32_t value);
    void set_mode(std::int32_t value);
    void set_continue_count(std::int32_t value);
    void set_field_1f8(std::int32_t value);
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
    std::int32_t clamped_field_1fc();
    std::int32_t clamped_field_1f4();
    std::int32_t clamped_field_204();
    // Title-state accessors used by the title update.
    std::int32_t field_7c_value();
    void increment_field_7c();
    void set_field_7c(std::int32_t value);
    std::int32_t field_80_value();
    void set_field_80(std::int32_t value);
    std::int32_t field_2bc_value();
    void set_field_2bc(std::int32_t value);
    void set_field_74(std::int32_t value);
    void set_flag5(std::uint32_t value);
    void set_flag6(std::uint32_t value);
    // Forward to the primary context's PlayerRecord.
    void set_player_field_08(std::int32_t value);
    void set_player_field_0c(std::int32_t value);
};
extern Session session;
PlayerTable& player_table();
PlayerRecord* player_record(std::int32_t index);
EnemyController* enemy_controller(std::int32_t index);
static_assert(sizeof(PlayerTable) == 0x228);
static_assert(offsetof(PlayerTable,field_1e0) == 0x1e0);
static_assert(offsetof(PlayerTable,field_220) == 0x220);
#if defined(_M_IX86)
static_assert(sizeof(Session) == 0x2c0);
static_assert(offsetof(Session,field_60) == 0x60);
static_assert(offsetof(Session,flags) == 0x6c);
static_assert(offsetof(PlayerTable,field_1fc) == 0x1fc);
static_assert(offsetof(Session,table) == 0x88);
static_assert(offsetof(Session,field_2b0) == 0x2b0);
#endif
}
