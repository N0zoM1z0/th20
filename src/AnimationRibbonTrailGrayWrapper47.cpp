#include "NativeRibbonTrailGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t line_effect_gray_allocator_label[];
extern template EffectLineEffectInf* DiagnosticAllocator::allocate_object<
    EffectLineEffectInf,SprtInf*>(const char*,SprtInf*);
std::int32_t __cdecl create_trail_gray(SprtInf* animation,const EffectParameters* parameters,std::int32_t token) {
    EffectLineEffectInf* const group=process_allocator->allocate_object<
        EffectLineEffectInf,SprtInf*>(
        reinterpret_cast<const char*>(line_effect_gray_allocator_label),
        animation);
    return group->configure_gray(parameters->position,token);
}
}
