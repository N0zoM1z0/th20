#include "NativeRibbonSoloGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t native_ribbon_solo_marker_56ecc0[];
extern template EffectFanSparkInf* DiagnosticAllocator::allocate_object<
    EffectFanSparkInf, SprtInf*>(const char*,SprtInf*);
std::int32_t __cdecl configure_ribbon_solo_group_45dc70(
    SprtInf* animation,const EffectParameters* parameters,std::int32_t token) {
    EffectFanSparkInf* const group=process_allocator->allocate_object<
        EffectFanSparkInf,SprtInf*>(
        reinterpret_cast<const char*>(native_ribbon_solo_marker_56ecc0),
        animation);
    return group->configure_group_45db30(*reinterpret_cast<const NativeRibbonSoloGroupOptions*>(parameters),token);
}
}
