// Complete original 47B ribbon diagnostic allocation/configuration wrapper.
// The native 156B C++17 allocation owner is declared extern template here,
// preventing a conflicting C++20 template instantiation.
#include "NativeRibbonPolygonGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t native_ribbon_type_marker_56edf8[];
extern template EffectLineSparkInf* DiagnosticAllocator::allocate_object<
    EffectLineSparkInf, SprtInf*>(const char*, SprtInf*);
std::int32_t __cdecl configure_ribbon_group_45ec70(
    SprtInf* animation, const EffectParameters* parameters,
    std::int32_t token) {
    EffectLineSparkInf* const group = process_allocator->allocate_object<
        EffectLineSparkInf, SprtInf*>(
            reinterpret_cast<const char*>(native_ribbon_type_marker_56edf8),
            animation);
    return group->configure_group_45eb10(*reinterpret_cast<const NativeRibbonGroupOptions*>(parameters), token);
}
}
