#pragma once
// Original separate polygon/ribbon SprtFuncBaseInf group, distinct from
// EffectLineSpark2Inf (3 * 0x3D4 segments). The genuine 0x56EDDC vtable
// has update 0x45E770 and draw 0x45EA20, with 3 * 0x3C0 segments at +8.
#include "AnimationCallback.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "EffectParameters.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;
struct FVector;
struct NativeRibbonGroupOptions;
// Native element boundaries independently confirm 60 two-float positions,
// 60 four-byte color cells, and 60 float radii: 0x1E0+0xF0+0xF0=0x3C0.
struct NativeRibbonSegment {
    std::array<Vector2,60> perimeter;
    std::array<PackedColor, 60> vertex_colors;
    std::array<float,60> radii;
    NativeRibbonSegment() noexcept;
    void update_ribbon(float scale);
    void update_fan(float limit);
    void draw_ribbon(const FVector* position);
    void draw_fan(const FVector* position);
    void initialize_fan_palette(std::uint32_t color);
    void initialize_ribbon_palette(std::uint32_t color);
};
static_assert(offsetof(NativeRibbonSegment, vertex_colors) == 0x1E0);
static_assert(offsetof(NativeRibbonSegment, radii) == 0x2D0);
struct NativeRibbonGroupOptions {
    FVector position;
    std::uint8_t unused_parameter_lanes[0x18];
    std::uint32_t length_bits;
};
static_assert(offsetof(NativeRibbonGroupOptions, length_bits) == 0x24);
class EffectLineSparkInf : public SprtFuncBaseInf {
public:
    // Native group constructor invokes the actual std::array constructor
    // directly at +8, not a competing wrapper object constructor.
    std::array<NativeRibbonSegment, 3> segments;
    union { std::uint32_t unread_length_bits; float control_b48_float; };
    Timer age;
    // Original +0xB5C 4-byte zero-initialized storage is independently
    // attested by group ctor and original 0xB60 deleting-wrapper extent.
    void* resource_token_b5c;
    explicit EffectLineSparkInf(SprtInf* owner);
    std::int32_t configure(const NativeRibbonGroupOptions& options,
                                          std::int32_t token);
    std::int32_t update() override;
    std::int32_t draw() override;
};
static_assert(sizeof(NativeRibbonSegment) == 0x3C0);
static_assert(sizeof(std::array<NativeRibbonSegment,3>) == 0xB40);
static_assert(offsetof(EffectLineSparkInf, segments) == 8);
static_assert(offsetof(EffectLineSparkInf, age) == 0xB4C);
static_assert(offsetof(EffectLineSparkInf, resource_token_b5c) == 0xB5C);
static_assert(sizeof(EffectLineSparkInf) == 0xB60);
} // namespace th20
