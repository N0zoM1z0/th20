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
    std::int32_t mode_10;
    std::uint32_t field_14;
    std::uint32_t alpha_18;
    std::uint32_t field_1c,field_20,field_24,field_28,field_2c;
    th20::Timer timer_30;
    std::uint32_t view_40;
    void initialize_423bf0(std::int32_t mode,std::uint32_t p1,std::uint32_t p2,
                           std::uint32_t p3,std::uint32_t p4,std::int32_t draw_priority);
};
namespace th20 {
using ScreenInf = ::ScreenInf;
#if defined(_M_IX86)
static_assert(sizeof(ScreenInf)==0x44);
static_assert(offsetof(ScreenInf,timer_30)==0x30);
static_assert(offsetof(ScreenInf,view_40)==0x40);
#endif
ScreenInf* __cdecl screen_factory_4250f0(std::int32_t mode,std::uint32_t p1,
    std::uint32_t p2,std::uint32_t p3,std::uint32_t p4,std::int32_t priority,std::uint32_t view);
ScreenInf* screen_effect_priority(std::int32_t mode, std::uint32_t p1,
    std::uint32_t p2, std::uint32_t p3, std::uint32_t p4, std::int32_t priority);
// Native 37B default-priority wrapper, selected by BombBaseInf/Screen callers.
ScreenInf* __cdecl screen_effect_default_425090(std::int32_t mode,std::uint32_t p1,
    std::uint32_t p2,std::uint32_t p3,std::uint32_t p4);
}
