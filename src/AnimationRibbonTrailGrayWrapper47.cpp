#include "NativeRibbonTrailGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t native_ribbon_trail_gray_marker_56ed88[];
extern template EffectLineEffectInf* DiagnosticAllocator::allocate_object<
    EffectLineEffectInf,SprtInf*>(const char*,SprtInf*);
std::int32_t __cdecl create_trail_gray_45e520(SprtInf* animation,const EffectParameters* parameters,std::int32_t token) {
    EffectLineEffectInf* const group=process_allocator->allocate_object<
        EffectLineEffectInf,SprtInf*>(
        reinterpret_cast<const char*>(native_ribbon_trail_gray_marker_56ed88),
        animation);
    return group->configure_gray_45e240(parameters->vector_00,token);
}
}
