#include "NativeRibbonTrailGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t native_ribbon_trail_pink_marker_56ed38[];
extern template NativeRibbonTrailGroup* DiagnosticAllocator::allocate_object<
    NativeRibbonTrailGroup,Animation*>(const char*,Animation*);
std::int32_t __cdecl create_trail_pink_45e550(Animation* animation,const EffectParameters* parameters,std::int32_t token) {
    NativeRibbonTrailGroup* const group=process_allocator->allocate_object<
        NativeRibbonTrailGroup,Animation*>(
        reinterpret_cast<const char*>(native_ribbon_trail_pink_marker_56ed38),
        animation);
    group->configure_pink_45e3a0(parameters->vector_00,token);
    return 0;
}
}
