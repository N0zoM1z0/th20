#pragma once
// ScreenInf uses an actual TaskInf base and a Timer at original +0x30.
#include "TaskInfo.hpp"
#include "Timer.hpp"
#include <cstddef>
#include <cstdint>
class ScreenInf : public th20::TaskInf {
public:
    ScreenInf() noexcept;
    ~ScreenInf() override;
    std::int32_t effect_mode;
    std::uint32_t unread_word;
    std::uint32_t alpha;
    std::uint32_t param1,param2,param3,param4,release_requested;
    th20::Timer timer;
    std::uint32_t point_index;
    void initialize(std::int32_t mode,std::uint32_t p1,std::uint32_t p2,
                           std::uint32_t p3,std::uint32_t p4,std::int32_t draw_priority);
};
namespace th20 {
using ScreenInf = ::ScreenInf;
#if defined(_M_IX86)
static_assert(sizeof(ScreenInf)==0x44);
static_assert(offsetof(ScreenInf,timer)==0x30);
static_assert(offsetof(ScreenInf,point_index)==0x40);
#endif
ScreenInf* __cdecl screen_factory(std::int32_t mode,std::uint32_t p1,
    std::uint32_t p2,std::uint32_t p3,std::uint32_t p4,std::int32_t priority,std::uint32_t view);
ScreenInf* screen_effect_priority(std::int32_t mode, std::uint32_t p1,
    std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::int32_t priority);
// Native 37B default-priority wrapper, selected by BombBaseInf/Screen callers.
ScreenInf* __cdecl screen_effect_default(std::int32_t mode,std::uint32_t p1,
    std::uint32_t p2,std::uint32_t p3,std::uint32_t p4);
// Screen-space rectangle in pixels.
struct FloatRect {
    float left, top, right, bottom;
};
static_assert(sizeof(FloatRect) == 16);
// Draws a solid colored rectangle over the current viewport (0x00423650).
void __cdecl screen_draw_rect(const FloatRect* rectangle, std::uint32_t color);
}
