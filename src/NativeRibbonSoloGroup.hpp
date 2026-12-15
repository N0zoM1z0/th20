#pragma once
// Independently observed one-segment ribbon SprtFuncBaseInf group at
// original 0x56ECA4 vtable. Distinct from the three-segment 0x56EDDC group.
#include "NativeRibbonPolygonGroup.hpp"
namespace th20 {
struct NativeRibbonSoloGroupOptions;
class EffectFanSparkInf : public SprtFuncBaseInf {
public:
    std::array<NativeRibbonSegment,1> segments_08;
    union { std::uint32_t control_3c8; float control_3c8_float; };
    Timer timer_3cc;
    void* resource_token_3dc;
    explicit EffectFanSparkInf(SprtInf* owner);
    std::int32_t configure_group_45db30(const NativeRibbonSoloGroupOptions& config, std::int32_t token);
    std::int32_t update() override;
    std::int32_t draw() override;
};
static_assert(sizeof(std::array<NativeRibbonSegment,1>)==0x3C0);
static_assert(offsetof(EffectFanSparkInf,segments_08)==8);
static_assert(offsetof(EffectFanSparkInf,timer_3cc)==0x3CC);
static_assert(offsetof(EffectFanSparkInf,resource_token_3dc)==0x3DC);
static_assert(sizeof(EffectFanSparkInf)==0x3E0);
} // namespace th20
