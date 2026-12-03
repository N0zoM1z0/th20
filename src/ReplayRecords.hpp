#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>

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
    char name[16];
    __time64_t timestamp;
    std::uint8_t unresolved_18[0xB8];
    float slowdown;
    std::uint32_t field_d4;
    std::int32_t character;
    std::int32_t shot[5];
    std::int32_t difficulty;
    std::int32_t stage;
};
static_assert(offsetof(ReplayInfo, timestamp) == 0x10);
static_assert(offsetof(ReplayInfo, slowdown) == 0xD0);
static_assert(offsetof(ReplayInfo, character) == 0xD8);
static_assert(offsetof(ReplayInfo, shot) == 0xDC);
static_assert(offsetof(ReplayInfo, difficulty) == 0xF0);
static_assert(offsetof(ReplayInfo, stage) == 0xF4);

// A loaded replay; its summary pointer is at +0x1C (folded getter 0x00421810).
struct ReplayRecord {
    std::uint8_t unresolved_00[0x1C];
    ReplayInfo* summary;
    ReplayInfo* info() const;
};
static_assert(offsetof(ReplayRecord, summary) == 0x1C);} // namespace th20
