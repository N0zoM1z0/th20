#pragma once
// Native 0xBAC-byte polygon Motion group, shared with its C++17 factory.
// One canonical C++ class owns the real three 0x3D4-byte polygon segments.
#include "AnimationCallback.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"
#include "NativePolygonSegmentSlot.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;

struct NativePolygonGroupOptions {
    FVector position;
    std::uint8_t unused_parameter_lanes[0x18];
    std::uint32_t length_bits;
    std::uint8_t follow_animation;
};
static_assert(offsetof(NativePolygonGroupOptions,length_bits)==0x24);
static_assert(offsetof(NativePolygonGroupOptions,follow_animation)==0x28);

// The native 8B SprtFuncBaseInf base owns the vptr and SprtInf* at +4.
// A further opaque four-byte token at +0xB98 has provisional pointer
// semantics; its address/storage and native raw-word assignments are proven.
class EffectLineSpark2Inf : public SprtFuncBaseInf {
public:
    // The actual group ctor constructs std::array directly at offset 0x08.
    std::array<NativePolygonSegmentSlot,3> segments;
    union { std::uint32_t unread_length_bits; float control_b84_float; };
    Timer age;
    // Opaque four-byte resource token, pointer interpretation provisional.
    void* unread_effect_token;
    FVector fixed_position;
    std::uint8_t follow_animation;

    explicit EffectLineSpark2Inf(SprtInf* owner);
    ~EffectLineSpark2Inf() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t configure(const NativePolygonGroupOptions& config,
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
