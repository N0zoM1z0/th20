#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <ctime>
#include "Session.hpp"
#include "IntrusiveLink.hpp"
#include "TaskInfo.hpp"
#include "Configuration.hpp"
#include "Rectangle.hpp"
#include "FourCC.hpp"

namespace th20 {

constexpr std::uint32_t replay_file_magic = four_cc('t', '2', '0', 'r');
constexpr std::uint32_t replay_user_block_magic = four_cc('U', 'S', 'E', 'R');
// 48-byte replay file header. Unknown fields keep their observed widths.
struct ReplayFileHeaderInf {
    std::uint32_t magic;
    std::uint16_t version;
    std::uint8_t reserved_after_version, reserved_middle_byte, reserved_before_user_data_offset;
    std::uint32_t user_data_offset, unchecked_constant, reserved_after_constant;
    std::uint8_t reserved_first_trailing_byte, reserved_second_trailing_byte;
    std::uint8_t padding_before_header_size[2];
    std::uint32_t header_size, summary_size, stage_size, packed_size, unpacked_size;
    ReplayFileHeaderInf();
};
static_assert(sizeof(ReplayFileHeaderInf) == 0x30);
static_assert(offsetof(ReplayFileHeaderInf, user_data_offset) == 0x0c);
static_assert(offsetof(ReplayFileHeaderInf, packed_size) == 0x28);

// Replay summary read by the title replay list. Only the fields the list
// prints are typed; array extents are bounded by the next observed field.
struct ReplayInfo {
    char name[9];
    char name_padding;
    struct Flags {
        std::uint8_t practice : 1;
        std::uint8_t spell_practice : 1;
        std::uint8_t unresolved : 6;
        Flags();
    } flags;
    std::uint8_t padding_after_flags[1];
    __time64_t timestamp;
    std::uint64_t score;
    Configuration configuration;
    float slowdown;
    std::int32_t recorded_stage_count;
    std::int32_t character;
    std::int32_t shot[4];
    std::uint8_t component_states[4];
    std::int32_t difficulty;
    std::int32_t stage;
    std::int32_t continues;
    std::int32_t spell;
    ReplayInfo();
};
static_assert(offsetof(ReplayInfo, timestamp) == 0x10);
static_assert(offsetof(ReplayInfo, slowdown) == 0xD0);
static_assert(offsetof(ReplayInfo, character) == 0xD8);
static_assert(offsetof(ReplayInfo, shot) == 0xDC);
static_assert(offsetof(ReplayInfo, difficulty) == 0xF0);
static_assert(offsetof(ReplayInfo, stage) == 0xF4);
static_assert(offsetof(ReplayInfo, score) == 0x18);
static_assert(offsetof(ReplayInfo, spell) == 0xFC);

// Each stage saves its own copy of the PlayerTable.
struct ReplayPlayerTable : PlayerTable {
    using PlayerTable::operator=;
};

// Per-stage replay state; table holds the player table at the start of the stage.
struct ReplayStageDataHeaderInf {
    std::int32_t stage_number;
    std::uint32_t random_seed;
    std::int32_t button_count, stream_size;
    IntPoint position;
    std::uint32_t focus_mode;
    // Encoded spell card capture times, one per card in the stage.
    std::uint32_t spell_times[20];
    ReplayPlayerTable table;
    struct Flags {
        std::uint32_t new_game : 1;
        std::uint32_t unresolved : 31;
        Flags();
    } flags;
    ReplayStageDataHeaderInf();
};
static_assert(sizeof(ReplayStageDataHeaderInf) == 0x2a0);

struct ReplayButtonSample {
    std::uint16_t first, second, third;
    ReplayButtonSample();
};
class ReplayRecDataInf {
public:
    std::array<ReplayButtonSample, 36000> buttons;
    std::array<std::uint8_t, 36000> auxiliary;
    ReplayButtonSample* button_cursor;
    std::uint8_t* auxiliary_cursor;
    IntrusiveLink<ReplayRecDataInf> link;
    ReplayRecDataInf();
    ~ReplayRecDataInf();
    std::int32_t button_count();
    std::int32_t buttons_size();
    std::int32_t auxiliary_size();
    std::int32_t serialized_size();
    std::int32_t append_auxiliary(std::uint8_t amount);
    std::int32_t append_buttons(std::uint16_t first, std::uint16_t second, std::uint16_t third);
};
static_assert(offsetof(ReplayRecDataInf, auxiliary) == 0x34bc0);
static_assert(offsetof(ReplayRecDataInf, link) == 0x3d868);

using ReplayInputQueue = IntrusiveLink<ReplayRecDataInf>;
template<> void IntrusiveLink<ReplayRecDataInf>::reset_links();
template<> IntrusiveLink<ReplayRecDataInf>* IntrusiveLink<ReplayRecDataInf>::back();
template<> void IntrusiveLink<ReplayRecDataInf>::append(IntrusiveLink<ReplayRecDataInf>* chunk);
struct ReplayStageSlot {
    ReplayButtonSample* buttons;
    ReplayButtonSample* button_cursor;
    std::uint8_t* auxiliary;
    std::uint8_t* auxiliary_cursor;
    ReplayStageDataHeaderInf* state;
    std::int32_t frame_index;
    IntrusiveLink<ReplayStageSlot> link;
    ReplayStageSlot();
    ~ReplayStageSlot();
    void reset_cursors();
    void begin_playback();
};
static_assert(sizeof(ReplayStageSlot) == 0x2C);

struct ReplayFlagWord {
    union {
        std::uint32_t bits;
        struct { std::uint32_t finalized:1, stopped:1, unused_bits:30; } fields;
    };
    ReplayFlagWord() noexcept;
};
} // namespace th20

// Global replay task (RTTI: .?AVReplayInf@@).
class ReplayInf : public th20::TaskInf {
public:
    ReplayInf();
    ~ReplayInf() override;
    std::int32_t replay_mode;
    std::uint32_t fast_forwarding;
    th20::ReplayFileHeaderInf* header;
    th20::ReplayInfo* summary;
    std::array<th20::ReplayStageDataHeaderInf*, 8> recorded_states;
    th20::ReplayInputQueue input_heads[8];
    th20::IntrusiveLink<th20::ReplayRecDataInf>* active_input;
    std::int32_t chunk_count;
    std::array<th20::ReplayStageSlot, 8> stages;
    std::uint8_t* decoded_data;
    std::uint8_t recorded_fps;
    std::int32_t frame_count;
    th20::funcChainInf* extra_node;
    std::int32_t recording_index;
    th20::ReplayFlagWord replay_flags;
    char source_filename[0x100];
    th20::IntrusiveLink<th20::ReplayRecDataInf>* append_chunk(std::int32_t stage_index);
    th20::ReplayInfo* info() const;
    // State recorded at the start of stage INDEX of a loaded replay, or nullptr.
    th20::ReplayStageDataHeaderInf* stage(std::int32_t index);
    // The four characters at source_filename[7], as a NUL-terminated shared buffer.
    char* version_text();
    const char* source_path();
    std::int32_t read_file(const char* filename);
    std::int32_t initialize(std::int32_t mode, const char* filename);
    void enable() override;
    void disable() override;
    void release_stage_chunks(std::int32_t stage_index);
    void clear_playback_stopped();
    void begin_stage();
    std::uint32_t playback_stopped();
    void mark_playback_stopped();
    std::int32_t play_frame();
    std::int32_t record_frame();
    std::int32_t update_overlay();
    std::int32_t draw_overlay();
    std::int32_t capture_session(std::int32_t stage_code);
    std::int32_t save(const char* path, const char* name, std::int32_t slot, std::int32_t overwrite);
    std::int32_t is_playing_back() const;
    // Stage state being recorded in this run, or nullptr.
    th20::ReplayStageDataHeaderInf* recorded_stage(std::int32_t index);
};
namespace th20 {
using ReplayRecord = ::ReplayInf;
extern ReplayRecord* current_replay_record;
static_assert(sizeof(ReplayRecord)==0x360);
static_assert(offsetof(ReplayRecord, summary) == 0x1C);
static_assert(offsetof(ReplayRecord, input_heads) == 0x40);
static_assert(offsetof(ReplayRecord, replay_flags) == 0x25c);
// Allocates and loads a replay file; nullptr on failure (game/replay.cpp, 0x0050A8E0).
ReplayRecord* load_replay(const char* path);
ReplayRecord* create_replay(std::int32_t mode, const char* path);
static_assert(offsetof(ReplayRecord, stages) == 0xE8);
static_assert(offsetof(ReplayRecord, source_filename) == 0x260);
} // namespace th20
