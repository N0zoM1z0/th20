#pragma once
// Native EffectMenuWindowInf from effmenuwindow.cpp: a 0x48-byte callback effect
// (vtable 0x56EFA0) that draws a framed window centred on its SprtInf.
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

class SprtInf;

class EffectMenuWindowInf : public SprtFuncBaseInf {
public:
    FVector position;
    FVector size;
    PackedColor color;
    // Pointer-typed (the /sdl allocation runs __autoclassinit2); no reviewed
    // method reads it.
    void* unread_pointer = nullptr;
    Timer frame_timer;
    // Counts down after the close event; the effect retires when it expires.
    Timer close_timer;

    explicit EffectMenuWindowInf(SprtInf* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t interrupt(std::int32_t event) override;
    std::int32_t configure(const EffectParameters& parameters, std::int32_t token);
};

#if defined(_M_IX86)
static_assert(offsetof(EffectMenuWindowInf, position) == 0x08);
static_assert(offsetof(EffectMenuWindowInf, size) == 0x14);
static_assert(offsetof(EffectMenuWindowInf, color) == 0x20);
static_assert(offsetof(EffectMenuWindowInf, unread_pointer) == 0x24);
static_assert(offsetof(EffectMenuWindowInf, frame_timer) == 0x28);
static_assert(offsetof(EffectMenuWindowInf, close_timer) == 0x38);
static_assert(sizeof(EffectMenuWindowInf) == 0x48);
#endif

// Effect-table factory (table record at 0x5AFC40, factory slot +0x1C).
std::int32_t __cdecl spawn_menu_window_effect(
    SprtInf* animation, const EffectParameters* parameters, std::int32_t token);

} // namespace th20
