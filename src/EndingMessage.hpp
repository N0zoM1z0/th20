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
class SprtGroupInf;

struct EndingInstruction {
    std::uint16_t time;
    std::uint8_t opcode, payload_size;
    // The first word starts the variable-length payload.
    std::int32_t arguments[1];
};

struct EndingResource {
    struct Entry {
        std::uint32_t unread_leading_word;
        std::uint32_t script_offset;
    } entries[1];
};

struct EndingCommandFlags {
    std::uint32_t bits;
};

class EndingMsgInf {
public:
    std::int32_t ending_index;
    Timer age, script_time, wait;
    std::array<SprtID, 5> lines, ruby_lines;
    const EndingInstruction* cursor;
    FVector positions[2];
    const char* pending_filename;
    EndingCommandFlags command_flags;
    std::int32_t line_index;
    std::uint32_t text_style, text_color;
    std::array<SprtGroupInf*, 4> files;
    std::array<SprtID, 16> spawned;
    Worker worker;
    std::int32_t pending_file_index;

    EndingMsgInf(const EndingInstruction* first_command, std::int32_t index);
    ~EndingMsgInf();
    void allow_fast_forward();
    std::uint32_t waiting_for_file();
    std::uint32_t fast_forward_allowed();
    std::int32_t execute_frame();
    std::int32_t tick();
    std::int32_t load_pending_file();
};

} // namespace th20

// The scheduler owner has a global RTTI name and publishes a separate message
// interpreter through message.
class EndingInf : public th20::TaskInf {
public:
    std::uint32_t unread_task_word;
    th20::EndingResource* script_resource;
    th20::EndingMsgInf* message;
    std::int32_t ending_index;
    th20::EndingCommandFlags ending_flags;
    std::int32_t elapsed_frames;

    EndingInf() noexcept;
    ~EndingInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t update();
    std::int32_t draw();
    std::uint32_t skip_locked();
    std::uint32_t fast_forward_locked();
    std::uint32_t loading();
    std::uint32_t finished();
    th20::EndingResource* read_script(const char* path);
    std::int32_t load_next();
};

namespace th20 {
extern EndingInf* current_ending;
EndingInf* create_ending();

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
