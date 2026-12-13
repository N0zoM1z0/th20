#pragma once
// Native EffectShortLineEffect3Inf from effshortline3.cpp: a 0x2D18-byte
// callback effect (vtable 0x56F20C) that draws 32 fading 30-point line strips.
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace th20 {

class Animation;

struct ShortLine3Segment {
    std::array<Vector2, 30> points;
    std::array<PackedColor, 30> colors;
    void initialize(float direction, float step, float length, PackedColor color);
    // Draws COUNT points starting at START around ORIGIN.
    void draw(const Vector3* origin, std::int32_t start, std::int32_t count);
};

class EffectShortLineEffect3Inf : public AnimationCallback {
public:
    std::array<ShortLine3Segment, 32> segments;
    Timer timer;

    explicit EffectShortLineEffect3Inf(Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const EffectParameters& parameters, std::int32_t token);
};

#if defined(_M_IX86)
static_assert(sizeof(ShortLine3Segment) == 0x168);
static_assert(offsetof(EffectShortLineEffect3Inf, segments) == 0x08);
static_assert(offsetof(EffectShortLineEffect3Inf, timer) == 0x2D08);
static_assert(sizeof(EffectShortLineEffect3Inf) == 0x2D18);
#endif

// Effect-table factory (table record at 0x5AFC00, factory slot +0x1C).
std::int32_t __cdecl spawn_short_line3_effect(
    Animation* animation, const EffectParameters* parameters, std::int32_t token);

} // namespace th20
