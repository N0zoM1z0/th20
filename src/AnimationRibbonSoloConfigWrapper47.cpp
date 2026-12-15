#include "NativeRibbonSoloGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t fan_spark_allocator_label[];
extern template EffectFanSparkInf* DiagnosticAllocator::allocate_object<
    EffectFanSparkInf, SprtInf*>(const char*,SprtInf*);
std::int32_t __cdecl configure_ribbon_solo_group(
    SprtInf* animation,const EffectParameters* parameters,std::int32_t token) {
    EffectFanSparkInf* const group=process_allocator->allocate_object<
        EffectFanSparkInf,SprtInf*>(
        reinterpret_cast<const char*>(fan_spark_allocator_label),
        animation);
    return group->configure(*reinterpret_cast<const NativeRibbonSoloGroupOptions*>(parameters),token);
}
}
