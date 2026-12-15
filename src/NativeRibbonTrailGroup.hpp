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
    std::array<Vector2,64> vertices_08;
    std::array<PackedColor,64> colors_208;
    float angle_308;
    Timer timer_30c;
    void* token_31c;
    explicit EffectLineEffectInf(SprtInf* owner);
    std::int32_t configure_gray_45e240(const FVector& position, std::int32_t unused_token);
    std::int32_t configure_pink_45e3a0(const FVector& position, std::int32_t token);
    std::int32_t update() override;
    std::int32_t draw() override;
};
static_assert(offsetof(EffectLineEffectInf,vertices_08)==0x08);
static_assert(offsetof(EffectLineEffectInf,colors_208)==0x208);
static_assert(offsetof(EffectLineEffectInf,angle_308)==0x308);
static_assert(offsetof(EffectLineEffectInf,timer_30c)==0x30C);
static_assert(offsetof(EffectLineEffectInf,token_31c)==0x31C);
static_assert(sizeof(EffectLineEffectInf)==0x320);
}
