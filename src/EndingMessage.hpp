#pragma once

#include "AnimationHandle.hpp"
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"
#include "Worker.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace th20 {
class AnimationFile;

struct EndingInstruction {
    std::uint16_t time;
    std::uint8_t opcode, payload_size;
    // The first word starts the variable-length payload.
    std::int32_t arguments[1];
};

struct EndingResource {
    std::uint32_t field_00;
    std::uint32_t script_offset;
};

struct EndingMsgInf {
    std::int32_t ending_index;
    Timer age, script_time, wait;
    std::array<AnimationHandle, 5> lines, ruby_lines;
    const EndingInstruction* cursor;
    Vector3 positions[2];
    const char* pending_filename;
    std::uint32_t command_flags;
    std::int32_t line_index;
    std::uint32_t text_style, text_color;
    std::array<AnimationFile*, 4> files;
    std::array<AnimationHandle, 16> spawned;
    Worker worker;
    std::int32_t pending_file_index;

    EndingMsgInf(const EndingInstruction* first_command, std::int32_t index);
    ~EndingMsgInf();
    std::int32_t execute_frame();
    std::int32_t tick();
    std::int32_t load_pending_file();
};

// The scheduler owner publishes a separate message interpreter at +0x18.
struct EndingInf : TaskInfo {
    std::uint32_t field_10;
    EndingResource* script_resource;
    EndingMsgInf* message;
    std::int32_t ending_index;
    std::uint32_t ending_flags;
    std::uint32_t field_24;

    EndingInf() noexcept;
    ~EndingInf() override;
    std::uint32_t skip_locked();
    std::uint32_t loading();
    EndingResource* read_script(const char* path);
    std::int32_t load_next();
};

static_assert(offsetof(EndingInstruction, arguments) == 4);
#if defined(_M_IX86)
static_assert(sizeof(EndingMsgInf) == 0xf0);
static_assert(offsetof(EndingMsgInf, cursor) == 0x5c);
static_assert(offsetof(EndingMsgInf, spawned) == 0x9c);
static_assert(offsetof(EndingMsgInf, worker) == 0xdc);
static_assert(sizeof(EndingInf) == 0x28);
static_assert(offsetof(EndingInf, message) == 0x18);
#endif
}
