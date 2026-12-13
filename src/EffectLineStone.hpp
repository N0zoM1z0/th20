#pragma once
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include <array>

class EffectLineStoneInf : public th20::AnimationCallback {
public:
    std::array<th20::Vector2,80> points;
    std::array<th20::PackedColor,80> colors;
    float angle, turn;
    th20::Timer timer;
    std::int32_t token;
    explicit EffectLineStoneInf(th20::Animation* owner);
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const th20::EffectParameters& parameters, std::int32_t id);
};

#if defined(_M_IX86)
static_assert(sizeof(EffectLineStoneInf)==0x3e4);
static_assert(offsetof(EffectLineStoneInf,colors)==0x288);
static_assert(offsetof(EffectLineStoneInf,timer)==0x3d0);
#endif
