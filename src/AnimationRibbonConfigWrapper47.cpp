// Complete original 47B ribbon diagnostic allocation/configuration wrapper.
// The native 156B C++17 allocation owner is declared extern template here,
// preventing a conflicting C++20 template instantiation.
#include "NativeRibbonPolygonGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t line_spark_allocator_label[];
extern template EffectLineSparkInf* DiagnosticAllocator::allocate_object<
    EffectLineSparkInf, SprtInf*>(const char*, SprtInf*);
std::int32_t __cdecl configure_ribbon_group(
    SprtInf* animation, const EffectParameters* parameters,
    std::int32_t token) {
    EffectLineSparkInf* const group = process_allocator->allocate_object<
        EffectLineSparkInf, SprtInf*>(
            reinterpret_cast<const char*>(line_spark_allocator_label),
            animation);
    return group->configure(*reinterpret_cast<const NativeRibbonGroupOptions*>(parameters), token);
}
}
