#pragma once

#include "ProgressProfile.hpp"
#include "FourCC.hpp"

namespace th20 {

constexpr std::uint32_t progress_file_magic = four_cc('T', 'H', '0', '2');

// TH20 disk prefix, independently consumed by parsing and the complete writer.
// Bytes and words with no known role keep neutral names; default creation
// clears all 44 bytes.
struct ProgressFileHeader {
    std::uint32_t magic, file_size, version;
    std::uint32_t spell_size, profile_size, metadata_size, snapshot_size;
    std::uint8_t reserved_after_section_sizes[4];
    std::uint32_t unchecked_constant, compressed_size, decoded_size;
};
static_assert(sizeof(ProgressFileHeader)==44);
static_assert(offsetof(ProgressFileHeader, compressed_size)==0x24);
static_assert(offsetof(ProgressFileHeader, decoded_size)==0x28);

// ST record. Byte arrays with no known role keep neutral names. The name is
// initialized by the separate startup protocol, not by default construction.
struct ProgressMetadata {
    ProgressRecordHeader header;
    char name[10];
    // Ending completion bits, indexed by the selected message script.
    std::array<char, 32> ending_seen{};
    // Tracks heard in game; the music room indexes it through std::array.
    std::array<std::uint8_t, 32> music_heard{};
    std::uint8_t reserved_after_music_heard[2]{}, reserved_before_play_time[8]{};
    std::int64_t play_time=0;
    // Unlocked trophies; the title reads them through std::array::at.
    std::array<std::uint8_t, 128> trophies{};
    std::array<std::uint8_t, 64> continue_flags{};
    std::int32_t choices[2][4]={{0,8,8,8},{1,8,8,8}};
    std::int32_t extra_choices[2][4]={{0,8,8,8},{1,8,8,8}};
    std::array<std::uint32_t,9> stones={0,0,0,0,0,0,0,0,9};
    std::array<std::uint32_t,9> used_stones{};
    std::uint8_t integrity_salt_before_counter[32]{};
    std::uint8_t update_counter=0, checksum=0, integrity_salt_after_checksum[32]{};

    ProgressMetadata();
    void initialize();
    std::int32_t stone_count(std::int32_t choice);
    void increment_stone(std::uint32_t choice);
    void add_play_time(std::uint64_t hundredths);
    std::int32_t used_stone_count(std::int32_t choice);
    void set_used_stones(std::uint32_t choice, std::uint32_t count);
    void register_used_stone(std::uint32_t choice);
    std::uint8_t calculate_integrity() const;
    void update_integrity();
    std::int32_t verify_integrity();
};

// The enclosing save manager releases these buffers. Snapshot construction
// initializes their slots and constructs eighteen profiles plus one fallback.
struct ProgressSnapshot {
    std::uint32_t file_size=0;
    std::uint8_t* file_buffer=nullptr;
    std::uint8_t* decoded_buffer=nullptr;
    ProgressProfile profiles[2][9];
    ProgressProfile fallback;
    ProgressMetadata metadata;

    ProgressSnapshot() noexcept;
};

static_assert(sizeof(ProgressMetadata)==0x1f8);
static_assert(offsetof(ProgressMetadata, name)==0xc);
static_assert(offsetof(ProgressMetadata, ending_seen)==0x16);
static_assert(offsetof(ProgressMetadata, play_time)==0x60);
static_assert(offsetof(ProgressMetadata, trophies)==0x68);
static_assert(offsetof(ProgressMetadata, continue_flags)==0xe8);
static_assert(offsetof(ProgressMetadata, choices)==0x128);
static_assert(offsetof(ProgressMetadata, extra_choices)==0x148);
static_assert(offsetof(ProgressMetadata, stones)==0x168);
static_assert(offsetof(ProgressMetadata, used_stones)==0x18c);
static_assert(offsetof(ProgressMetadata, integrity_salt_before_counter)==0x1b0);
static_assert(offsetof(ProgressMetadata, checksum)==0x1d1);
static_assert(offsetof(ProgressMetadata, integrity_salt_after_checksum)==0x1d2);
#if defined(_M_IX86)
static_assert(offsetof(ProgressSnapshot, profiles)==0x10);
static_assert(offsetof(ProgressSnapshot, fallback)==0x8a460);
static_assert(offsetof(ProgressSnapshot, metadata)==0x91f48);
static_assert(sizeof(ProgressSnapshot)==0x92140);
#endif

} // namespace th20
