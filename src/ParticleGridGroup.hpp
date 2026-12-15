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
    std::array<SprtID,200> particles;
    std::array<FVector,200> leg_end_positions;
    std::array<FVector,200> leg_end_tangents;
    // Update treats all 200 words as integer stages (0, 1, 2), not floats.
    std::array<std::int32_t,200> particle_stages;
    FVector waypoint_center;
    FVector emitter_center;
    FVector origin;
    // Zeroed as a float by the constructor. The pointer member makes MSVC
    // /sdl zero-initialize the object.
    union { float unused_value; void* unused_value_pointer; };
    Timer emission_timer;
    explicit EffectChargePointInf(SprtInf* owner);
    std::int32_t configure(const FVector& unused_position, std::int32_t unused_token);
    std::int32_t update() override;
    std::int32_t on_release() override;
    std::int32_t interrupt(std::int32_t event) override;
};
static_assert(offsetof(EffectChargePointInf,particles)==0x08);
static_assert(offsetof(EffectChargePointInf,leg_end_positions)==0x328);
static_assert(offsetof(EffectChargePointInf,leg_end_tangents)==0xC88);
static_assert(offsetof(EffectChargePointInf,particle_stages)==0x15E8);
static_assert(offsetof(EffectChargePointInf,waypoint_center)==0x1908);
static_assert(offsetof(EffectChargePointInf,unused_value)==0x192C);
static_assert(offsetof(EffectChargePointInf,emission_timer)==0x1930);
static_assert(sizeof(EffectChargePointInf)==0x1940);
}
