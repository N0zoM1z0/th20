#pragma once
#include <cstddef>
#include <cstdint>

namespace th20 {
// Record tags as stored on disk: "CR" profile records and the "ST"
// metadata record.
constexpr std::uint16_t progress_profile_magic = 'C' | ('R' << 8);
constexpr std::uint16_t progress_metadata_magic = 'S' | ('T' << 8);
static_assert(progress_profile_magic == 0x5243 && progress_metadata_magic == 0x5453);

// Common CR/ST disk prefix, independently used by parsing and checksums.
struct ProgressRecordHeader {
    std::uint16_t magic, version;
    std::uint32_t checksum, size;
    ProgressRecordHeader();
    // Sum bytes [8,extent) of the complete containing CR/ST record. The signed
    // extent and readable containing storage are supplied by the caller.
    std::uint32_t calculate_checksum(std::int32_t extent) const;
};
// The 60-element score array and 63-element practice array have natural
// eight-byte alignment. Their constructors leave compiler padding alone.
struct ProgressScore {
    std::int64_t score=0;
    // Signed: the title score list sign-extends both bytes.
    std::int8_t stage=0, continues=0;
    char name[10]{};
    std::int64_t timestamp=0;
    float slowdown=0;
};
struct PracticeScore {
    std::int64_t score;
    std::int8_t cleared, reached;
    std::uint8_t padding_after_reached[2];
    PracticeScore();
    bool available() const;
};
static_assert(sizeof(ProgressRecordHeader) == 12);
static_assert(sizeof(ProgressScore) == 40);
static_assert(offsetof(ProgressScore, timestamp) == 24);
static_assert(sizeof(PracticeScore) == 16);
} // namespace th20
