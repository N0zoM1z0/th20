#pragma once
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Angle.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include <array>

class EffectStoneGaugeLineInf : public th20::AnimationCallback {
public:
    std::array<th20::Vector2,30> points;
    std::array<th20::PackedColor,30> colors;
    th20::Angle angle;
    float amplitude;
    th20::Timer timer;
    std::int32_t token;
    th20::Vector2 drift, offset;

    explicit EffectStoneGaugeLineInf(th20::Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const th20::EffectParameters& parameters, std::int32_t id);
};

#if defined(_M_IX86)
static_assert(sizeof(EffectStoneGaugeLineInf)==0x19c);
static_assert(offsetof(EffectStoneGaugeLineInf,points)==8);
static_assert(offsetof(EffectStoneGaugeLineInf,colors)==0xf8);
static_assert(offsetof(EffectStoneGaugeLineInf,angle)==0x170);
static_assert(offsetof(EffectStoneGaugeLineInf,timer)==0x178);
static_assert(offsetof(EffectStoneGaugeLineInf,drift)==0x18c);
static_assert(offsetof(EffectStoneGaugeLineInf,offset)==0x194);
#endif
