#pragma once

#include <cstdint>
#include <cstddef>
#include "AnimationHandle.hpp"
#include "Cursor.hpp"
#include "DialogueFlags.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"
#include <array>

namespace th20::dialogue_text {

// Original shared storage starts at 0x005c4a20; its allocation remains external.
extern char decoded_text[];

// Native ABI takes one byte and returns a full int, not a bool.
int is_lead(std::uint8_t value);

// Input includes its encoded NUL. Both passes must stay within result storage;
// a lead byte must have a non-NUL trail byte. Each call overwrites the shared
// result, so callers must consume or copy it before another call.
const char* decode(const char* input);

} // namespace th20::dialogue_text

namespace th20 {

// Complete nonvirtual message owner. Cursor owns its three containers.
class MsgInf {
public:
    void resume_animation();
    void clear_replay_dialogue_handles();
    std::int32_t state;
    Timer age, script_time, wait;
    std::array<SprtID, 4> portraits, portrait_overlays;
    SprtID unspawned_speaker_handle, first_line, second_line, first_ruby;
    SprtID second_ruby, boss_name_animation, box, unspawned_pause_handle;
    std::uint32_t unread_word, second_unread_word;
    Cursor cursor;
    std::int32_t third_unread_word;
    std::uint8_t* script;
    FVector positions[4];
    std::int32_t ready_state;
    DialogueFlags flags;
    std::int32_t line_index, continue_box, skip_cooldown, speaker;
    std::int32_t speaker_colors[4];
    FVector text_position;
    float text_width;
    std::int32_t unread_overlay_flag, box_style;

    explicit MsgInf(std::uint8_t* input);
    ~MsgInf();
    std::int32_t ready();
    std::int32_t execute_frame();
    std::int32_t update();
    void follow_box(SprtInf* animation);
    void retire_box();
    void size_box(float width, std::int32_t style);
    void rebuild_box(float x, float y, float width, std::int32_t style);
};

#if defined(_M_IX86)
static_assert(sizeof(MsgInf) == 0x140);
static_assert(offsetof(MsgInf, portraits) == 0x34);
static_assert(offsetof(MsgInf, portrait_overlays) == 0x44);
static_assert(offsetof(MsgInf, cursor) == 0x7C);
static_assert(offsetof(MsgInf, script) == 0xCC);
static_assert(offsetof(MsgInf, positions) == 0xD0);
static_assert(offsetof(MsgInf, ready_state) == 0x100);
static_assert(offsetof(MsgInf, flags) == 0x104);
static_assert(offsetof(MsgInf, text_position) == 0x128);
#endif

} // namespace th20
