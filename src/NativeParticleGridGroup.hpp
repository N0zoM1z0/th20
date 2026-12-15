#pragma once
#include "AnimationCallback.hpp"
#include "AnimationHandle.hpp"
#include "Vector3.hpp"
#include "Timer.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;
class EffectChargePointInf : public SprtFuncBaseInf {
public:
    std::array<AnimationHandle,200> colors_08;
    std::array<FVector,200> positions_328;
    std::array<FVector,200> vectors_c88;
    // Update treats all 200 words as integer stages (0, 1, 2), not floats.
    std::array<std::int32_t,200> stages_15e8;
    FVector extra_1908;
    FVector extra_1914;
    FVector extra_1920;
    // The physical 4-byte field is zeroed as float in the original ctor.
    // A pointer-like union view is provisional; C++17 MSVC /sdl requires
    // pointer-bearing class classification to emit the native autozero.
    union { float scalar_192c; void* provisional_pointer_192c; };
    Timer timer_1930;
    explicit EffectChargePointInf(SprtInf* owner);
    std::int32_t configure_45cfe0(const FVector& unused_position, std::int32_t unused_token);
    std::int32_t update() override;
    std::int32_t slot_0c() override;
    std::int32_t interrupt(std::int32_t event) override;
};
static_assert(offsetof(EffectChargePointInf,colors_08)==0x08);
static_assert(offsetof(EffectChargePointInf,positions_328)==0x328);
static_assert(offsetof(EffectChargePointInf,vectors_c88)==0xC88);
static_assert(offsetof(EffectChargePointInf,stages_15e8)==0x15E8);
static_assert(offsetof(EffectChargePointInf,extra_1908)==0x1908);
static_assert(offsetof(EffectChargePointInf,scalar_192c)==0x192C);
static_assert(offsetof(EffectChargePointInf,timer_1930)==0x1930);
static_assert(sizeof(EffectChargePointInf)==0x1940);
}
