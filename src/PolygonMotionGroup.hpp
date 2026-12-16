#pragma once
// EffectLineSpark2Inf: 0xBAC-byte polygon effect group with three
// 0x3D4-byte polygon segments.
#include "AnimationCallback.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"
#include "PolygonSegment.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;

struct PolygonGroupOptions {
    FVector position;
    std::uint8_t unused_parameter_lanes[0x18];
    std::uint32_t length_bits;
    std::uint8_t follow_animation;
};
static_assert(offsetof(PolygonGroupOptions,length_bits)==0x24);
static_assert(offsetof(PolygonGroupOptions,follow_animation)==0x28);

// The SprtFuncBaseInf base holds the vptr and the SprtInf* animation.
class EffectLineSpark2Inf : public SprtFuncBaseInf {
public:
    std::array<PolygonSegment,3> segments;
    union { std::uint32_t unread_length_bits; float length_float; };
    Timer age;
    // Opaque token, written by configure() and never read; its type is a guess.
    void* unread_effect_token;
    FVector fixed_position;
    std::uint8_t follow_animation;

    explicit EffectLineSpark2Inf(SprtInf* owner);
    ~EffectLineSpark2Inf() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const PolygonGroupOptions& config,
                                       std::int32_t value);
};
static_assert(sizeof(EffectLineSpark2Inf)==0xBAC);
static_assert(offsetof(SprtFuncBaseInf,animation)==4);
static_assert(offsetof(EffectLineSpark2Inf,segments)==8);
static_assert(offsetof(EffectLineSpark2Inf,unread_length_bits)==0xB84);
static_assert(offsetof(EffectLineSpark2Inf,age)==0xB88);
static_assert(offsetof(EffectLineSpark2Inf,unread_effect_token)==0xB98);
static_assert(offsetof(EffectLineSpark2Inf,fixed_position)==0xB9C);
static_assert(offsetof(EffectLineSpark2Inf,follow_animation)==0xBA8);
} // namespace th20
