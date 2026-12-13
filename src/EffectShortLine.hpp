#pragma once
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include <array>

class EffectShortLineEffectInf : public th20::AnimationCallback {
public:
    std::array<th20::Vector2,20> points;
    std::array<th20::PackedColor,20> colors;
    float angle;
    th20::Timer timer;
    explicit EffectShortLineEffectInf(th20::Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const th20::EffectParameters& parameters, std::int32_t token);
};

#if defined(_M_IX86)
static_assert(sizeof(EffectShortLineEffectInf)==0x10c);
static_assert(offsetof(EffectShortLineEffectInf,colors)==0xa8);
static_assert(offsetof(EffectShortLineEffectInf,timer)==0xfc);
#endif

class EffectShortLineEffect2Inf : public th20::AnimationCallback {
public:
    std::array<th20::Vector2,30> points;
    std::array<th20::PackedColor,30> colors;
    float angle;
    th20::Timer timer;
    explicit EffectShortLineEffect2Inf(th20::Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const th20::EffectParameters& parameters, std::int32_t token);
};

#if defined(_M_IX86)
static_assert(sizeof(EffectShortLineEffect2Inf)==0x184);
static_assert(offsetof(EffectShortLineEffect2Inf,colors)==0xf8);
static_assert(offsetof(EffectShortLineEffect2Inf,timer)==0x174);
#endif

