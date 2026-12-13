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
    std::uint32_t header_size, summary_size, stage_size, packed_size, unpacked_size;
    ReplayFileHeader();
};
static_assert(sizeof(ReplayFileHeader) == 0x30);
static_assert(offsetof(ReplayFileHeader, field_0c) == 0x0c);
static_assert(offsetof(ReplayFileHeader, packed_size) == 0x28);

// Replay summary read by the title replay list. Only the fields the list
// prints are typed; array extents are bounded by the next observed field.
struct ReplayInfo {
    char name[9];
    char field_09;
    struct Flags {
        std::uint8_t practice : 1;
        std::uint8_t spell_practice : 1;
        std::uint8_t unresolved : 6;
        Flags();
    } flags;
    std::uint8_t field_0b[1];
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

// A stage saves a full PlayerTable value, separately constructed from the live table.
struct ReplayPlayerTable : PlayerTable {
    using PlayerTable::operator=;
};

// Per-stage replay state; the player table at its start of stage is at +0x70.
struct ReplayStageState {
    std::int32_t stage_number;
    std::uint32_t random_seed;
    std::int32_t button_count, stream_size;
    IntPoint position;
    std::uint32_t field_18;
    std::uint32_t samples[20];
    ReplayPlayerTable table;
    struct Flags {
        std::uint32_t new_game : 1;
        std::uint32_t unresolved : 31;
        Flags();
    } flags;
    ReplayStageState();
};
static_assert(sizeof(ReplayStageState) == 0x2a0);

struct ReplayButtonSample {
    std::uint16_t first, second, third;
    ReplayButtonSample();
};
class ReplayInputChunk {
public:
    std::array<ReplayButtonSample, 36000> buttons;
    std::array<std::uint8_t, 36000> auxiliary;
    ReplayButtonSample* button_cursor;
    std::uint8_t* auxiliary_cursor;
    IntrusiveLink<ReplayInputChunk> link;
    ReplayInputChunk();
    ~ReplayInputChunk();
    std::int32_t button_count();
    std::int32_t buttons_size();
    std::int32_t auxiliary_size();
    std::int32_t serialized_size();
    std::int32_t append_auxiliary(std::uint8_t amount);
    std::int32_t append_buttons(std::uint16_t first, std::uint16_t second, std::uint16_t third);
};
static_assert(offsetof(ReplayInputChunk, auxiliary) == 0x34bc0);
static_assert(offsetof(ReplayInputChunk, link) == 0x3d868);

struct ReplayInputQueue : IntrusiveLink<ReplayInputChunk> {
    void reset_links();
    IntrusiveLink<ReplayInputChunk>* back();
    void append(IntrusiveLink<ReplayInputChunk>* chunk);
};
struct ReplayStageSlot {
    ReplayButtonSample* buttons;
    ReplayButtonSample* button_cursor;
    std::uint8_t* auxiliary;
    std::uint8_t* auxiliary_cursor;
    ReplayStageState* state;
    std::int32_t field_14;
    IntrusiveLink<ReplayStageSlot> link;
    ReplayStageSlot();
    ~ReplayStageSlot();
    void reset_cursors();
    void begin_playback();
};
static_assert(sizeof(ReplayStageSlot) == 0x2C);

// Replay task and owned disk state. The native RTTI name is ReplayInf.
struct ReplayRecord : TaskInfo {
    std::int32_t replay_mode;
    std::uint32_t field_14;
    ReplayFileHeader* header;
    ReplayInfo* summary;
    std::array<ReplayStageState*, 8> recorded_states;
    ReplayInputQueue input_heads[8];
    IntrusiveLink<ReplayInputChunk>* active_input;
    std::int32_t chunk_count;
    std::array<ReplayStageSlot, 8> stages;
    std::uint8_t* decoded_data;
    std::uint8_t field_24c;
    std::int32_t field_250;
    FunctionChainNode* extra_node;
    std::int32_t recording_index;
    std::uint32_t replay_flags;
    char field_260[0x100];
    IntrusiveLink<ReplayInputChunk>* append_chunk(std::int32_t stage_index);
    ReplayInfo* info() const;
    // State recorded at the start of stage INDEX, or nullptr. Bound by address:
    // NativeCardTimeSaveArchiveView::alternate_record_488770 owns 0x00488770.
    ReplayStageState* stage(std::int32_t index);
    // The four characters at +0x267, as a NUL-terminated shared buffer.
    char* version_text();
    const char* source_path();
    std::int32_t read_file(const char* filename);
    std::int32_t initialize(std::int32_t mode, const char* filename);
    void enable() override;
    void disable() override;
    void release_stage_chunks(std::int32_t stage_index);
    void clear_playback_stopped();
    std::uint32_t playback_stopped();
    void mark_playback_stopped();
    std::int32_t play_frame();
    std::int32_t record_frame();
    std::int32_t update_overlay();
    std::int32_t draw_overlay();
    std::int32_t capture_session(std::int32_t stage_code);
    std::int32_t save(const char* path, const char* name, std::int32_t slot, std::int32_t overwrite);
};
extern ReplayRecord* current_replay_record;
static_assert(sizeof(ReplayRecord)==0x360);
static_assert(offsetof(ReplayRecord, summary) == 0x1C);
static_assert(offsetof(ReplayRecord, input_heads) == 0x40);
static_assert(offsetof(ReplayRecord, replay_flags) == 0x25c);
// Allocates and loads a replay file; nullptr on failure (game/replay.cpp, 0x0050A8E0).
ReplayRecord* load_replay(const char* path);
static_assert(offsetof(ReplayRecord, stages) == 0xE8);
static_assert(offsetof(ReplayRecord, field_260) == 0x260);
} // namespace th20
