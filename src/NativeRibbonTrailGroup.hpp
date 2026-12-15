#pragma once
// Independently native-observed vtable 0x0056ED1C: 64 two-float points,
// 64 four-byte color records, angle, Timer and final four-byte pointer.
#include "AnimationCallback.hpp"
#include "EffectParameters.hpp"
#include "Vector2.hpp"
#include "Timer.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;
struct FVector;
class EffectLineEffectInf : public SprtFuncBaseInf {
public:
    std::array<Vector2,64> points;
    std::array<PackedColor,64> colors;
    float direction;
    Timer age;
    void* unread_effect_token;
    explicit EffectLineEffectInf(SprtInf* owner);
    std::int32_t configure_gray(const FVector& position, std::int32_t unused_token);
    std::int32_t configure_pink(const FVector& position, std::int32_t token);
    std::int32_t update() override;
    std::int32_t draw() override;
};
static_assert(offsetof(EffectLineEffectInf,points)==0x08);
static_assert(offsetof(EffectLineEffectInf,colors)==0x208);
static_assert(offsetof(EffectLineEffectInf,direction)==0x308);
static_assert(offsetof(EffectLineEffectInf,age)==0x30C);
static_assert(offsetof(EffectLineEffectInf,unread_effect_token)==0x31C);
static_assert(sizeof(EffectLineEffectInf)==0x320);
}
