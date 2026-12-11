#pragma once

#include "TaskInfo.hpp"
#include "Cursor.hpp"
#include "Timer.hpp"
#include "AnimationHandle.hpp"
#include <array>

namespace th20 {

class AnimationFile;

// Notice task owns the menu cursor and animation handles. ANM file
// storage is owned by the renderer's file slots.
class NoticeInf : public TaskInfo {
public:
    std::int32_t state = 0;
    Timer timer;
    Cursor cursor;
    std::array<AnimationHandle, 7> animations;
    AnimationHandle image_animation;
    std::int32_t finished_flag = 0;
    float image_x = 0.0f;
    std::uint32_t event = 0;
    AnimationFile* notice_file = nullptr;
    AnimationFile* image_file = nullptr;
    std::uint8_t* image_bytes = nullptr;
    std::int32_t phase = 0;
    char image_name[128]{};
    std::uint32_t image_size = 0;

    NoticeInf() noexcept;
    ~NoticeInf() override;
    void enable() override;
    void set_event(std::uint32_t event);
    std::int32_t finished();
    std::int32_t initialize();
    std::int32_t update();
    std::int32_t draw();
    void spawn_notice(std::int32_t index);
    void interrupt_notice(std::int32_t index);
};

extern NoticeInf* current_notice;
NoticeInf* create_notice(std::uint32_t event);

#if defined(_M_IX86)
static_assert(sizeof(NoticeInf) == 0x130);
static_assert(offsetof(NoticeInf, timer) == 0x14);
static_assert(offsetof(NoticeInf, cursor) == 0x24);
static_assert(offsetof(NoticeInf, animations) == 0x70);
static_assert(offsetof(NoticeInf, finished_flag) == 0x90);
static_assert(offsetof(NoticeInf, notice_file) == 0x9c);
static_assert(offsetof(NoticeInf, image_name) == 0xac);
#endif
} // namespace th20
