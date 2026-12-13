#pragma once

#include "AnimationCallback.hpp"
#include "AnimationHandle.hpp"
#include "EffectParameters.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"

#include <array>

// The native RTTI places this callback in the global namespace.
class EffectPyramidInf : public th20::AnimationCallback {
public:
    struct MarkerFlash {
        std::uint8_t active;
        std::int32_t frames;
    };

    explicit EffectPyramidInf(th20::Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t slot_0c() override;
    std::int32_t initialize(const th20::EffectParameters& parameters, std::int32_t token);
    std::int32_t interrupt(std::int32_t event) override;

    std::array<th20::Vector2, 12> points, draw_points;
    std::array<th20::PackedColor, 12> colors, draw_colors;
    std::array<th20::AnimationHandle, 4> markers;
    th20::AnimationHandle center_marker, driver;
    float field_140, radius;
    th20::PackedColor base_color;
    th20::Timer age, fade_timer;
    std::int32_t highlighted;
    std::uint8_t draw_center;
    std::array<th20::SelectionPulse, 4> pulses;
    std::array<MarkerFlash, 4> flashes;
};

#if defined(_M_IX86)
static_assert(sizeof(EffectPyramidInf) == 0x1b4);
static_assert(offsetof(EffectPyramidInf, draw_points) == 0x68);
static_assert(offsetof(EffectPyramidInf, draw_colors) == 0xf8);
static_assert(offsetof(EffectPyramidInf, driver) == 0x13c);
static_assert(offsetof(EffectPyramidInf, pulses) == 0x174);
static_assert(offsetof(EffectPyramidInf, flashes) == 0x194);
#endif
