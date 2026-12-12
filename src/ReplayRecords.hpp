#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include "Session.hpp"

namespace th20 {
// REF-025: the disk header is an actual 48-byte value. Unknown fields retain
// their observed widths; alignment gaps are supplied by the compiler.
struct ReplayFileHeader {
    std::uint32_t magic;
    std::uint16_t version;
    std::uint8_t byte_06, byte_07, byte_08;
    std::uint32_t field_0c, field_10, field_14;
    std::uint8_t byte_18, byte_19;
    std::uint8_t field_1a[2];
    std::uint32_t header_size, user_size, stage_size, packed_size, unpacked_size;
    ReplayFileHeader();
};
static_assert(sizeof(ReplayFileHeader) == 0x30);
static_assert(offsetof(ReplayFileHeader, field_0c) == 0x0c);
static_assert(offsetof(ReplayFileHeader, packed_size) == 0x28);

// Replay summary read by the title replay list. Only the fields the list
// prints are typed; array extents are bounded by the next observed field.
struct ReplayInfo {
    char name[10];
    std::uint8_t flag_0 : 1;
    // Set for a spell-practice replay; the list prints its spell number.
    std::uint8_t spell_practice : 1;
    std::uint8_t flags_unresolved : 6;
    std::uint8_t unresolved_0b[5];
    __time64_t timestamp;
    std::uint64_t score;
    std::uint8_t unresolved_20[0xB0];
    float slowdown;
    std::uint32_t field_d4;
    std::int32_t character;
    std::int32_t shot[5];
    std::int32_t difficulty;
    std::int32_t stage;
    std::int32_t continues;
    std::int32_t spell;
};
static_assert(offsetof(ReplayInfo, timestamp) == 0x10);
static_assert(offsetof(ReplayInfo, slowdown) == 0xD0);
static_assert(offsetof(ReplayInfo, character) == 0xD8);
static_assert(offsetof(ReplayInfo, shot) == 0xDC);
static_assert(offsetof(ReplayInfo, difficulty) == 0xF0);
static_assert(offsetof(ReplayInfo, stage) == 0xF4);
static_assert(offsetof(ReplayInfo, score) == 0x18);
static_assert(offsetof(ReplayInfo, spell) == 0xFC);

// Per-stage replay state; the player table at its start of stage is at +0x70.
struct ReplayStageState {
    std::uint8_t unresolved_00[0x70];
    PlayerTable table;
};
struct ReplayStageSlot {
    std::uint8_t unresolved_00[0x10];
    ReplayStageState* state;
    std::uint8_t unresolved_14[0x18];
};
static_assert(sizeof(ReplayStageSlot) == 0x2C);

// A loaded replay; its summary pointer is at +0x1C (folded getter 0x00421810).
struct ReplayRecord {
    std::uint8_t unresolved_00[0x1C];
    ReplayInfo* summary;
    std::uint8_t unresolved_20[0xC8];
    std::array<ReplayStageSlot, 8> stages;
    std::uint8_t unresolved_248[0x18];
    char field_260[11];
    ReplayInfo* info() const;
    // State recorded at the start of stage INDEX, or nullptr. Bound by address:
    // NativeCardTimeSaveArchiveView::alternate_record_488770 owns 0x00488770.
    ReplayStageState* stage(std::int32_t index);
    // The four characters at +0x267, as a NUL-terminated shared buffer.
    char* version_text();
    std::int32_t capture_session(std::int32_t stage_code);
    std::int32_t save(const char* path, const char* name, std::int32_t slot, std::int32_t overwrite);
};
extern ReplayRecord* current_replay_record;
static_assert(offsetof(ReplayRecord, summary) == 0x1C);
// Allocates and loads a replay file; nullptr on failure (game/replay.cpp, 0x0050A8E0).
ReplayRecord* load_replay(const char* path);
static_assert(offsetof(ReplayRecord, stages) == 0xE8);
static_assert(offsetof(ReplayRecord, field_260) == 0x260);
} // namespace th20
