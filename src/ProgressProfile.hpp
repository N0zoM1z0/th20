#pragma once
#include "ProgressRecords.hpp"
#include <array>
#include <type_traits>

namespace th20 {
// Native construction allocates 123 physical records; startup assigns the
// currently active 113. The roles of the remaining ten slots are unknown.
struct ProgressSpell {
    char name[192];
    std::int32_t captures[2]{}, attempts[2]{};
    std::uint32_t identifier=0, default_value=0;
    std::uint64_t practice_high_score=0;
    void record_practice_score(std::uint64_t tens);
    // Increments attempts[kind], saturating at 99999.
    void increment_attempt(std::int32_t kind);
    void increment_capture(std::int32_t kind);
};
struct ProgressStatistics {
    // Unsigned: the title player-data view divides it with __aulldiv.
    std::uint64_t play_time=0;
    // Stage-clear counts by mode, including and excluding continued runs.
    std::array<std::int32_t, 7> first{}, second{};
    std::uint32_t no_continue_clear=0, extra_no_continue_clear=0;
};
struct ProgressProfile {
    ProgressRecordHeader header;
    std::uint32_t character=0, profile_index=0;
    ProgressScore scores[7][10] = {0};
    std::array<ProgressSpell,123> spells = {0};
    std::uint32_t play_count=0;
    ProgressStatistics statistics = {0};
    PracticeScore practice[7][9];
    ProgressProfile() noexcept;
    void initialize();
    std::int32_t insert_current_score();
    void record_current_practice_score();
    void add_play_time(std::uint64_t hundredths);
};
// Native initialization consumes entries 0..112. The complete original table
// extent and startup definition remain pending; do not invent its remaining data.
// Signed: the spell-practice draw compares entries with jg.
extern std::int32_t progress_spell_defaults[];
static_assert(std::is_aggregate_v<ProgressScore>);
static_assert(sizeof(ProgressSpell)==0xe0);
static_assert(offsetof(ProgressSpell, captures)==0xc0);
static_assert(offsetof(ProgressSpell, attempts)==0xc8);
static_assert(offsetof(ProgressSpell, identifier)==0xd0);
static_assert(sizeof(ProgressStatistics)==72);
static_assert(sizeof(ProgressProfile)==0x7ae8);
static_assert(offsetof(ProgressProfile, scores)==0x18);
static_assert(offsetof(ProgressProfile, spells)==0xb08);
static_assert(offsetof(ProgressProfile, play_count)==0x76a8);
static_assert(offsetof(ProgressProfile, statistics)==0x76b0);
static_assert(offsetof(ProgressProfile, practice)==0x76f8);
} // namespace th20
