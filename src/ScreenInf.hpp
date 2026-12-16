#pragma once
// ScreenInf: full-screen fade, flash, shake and envelope task.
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
    // The four creation parameters change role with effect_mode
    // (screen_effect): fades, solid and hold use duration and color; flash
    // uses duration, flash_count and flash_color (alpha in the top byte);
    // shake uses duration and the start/end amplitudes; envelope uses the
    // strength and the rise, hold and fall frame counts.
    union { std::uint32_t duration; std::uint32_t envelope_strength; };
    union {
        std::uint32_t color;
        std::uint32_t flash_count;
        std::uint32_t shake_start_amplitude;
        std::uint32_t envelope_rise;
    };
    union { std::uint32_t flash_color; std::uint32_t shake_end_amplitude; std::uint32_t envelope_hold; };
    std::uint32_t envelope_fall;
    std::uint32_t release_requested;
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
// Creates a screen effect at the default priority.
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
