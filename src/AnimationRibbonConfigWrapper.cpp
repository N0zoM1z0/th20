// Allocates and configures a ribbon group. The C++17 allocation factory is
// declared extern template so this C++20 file does not instantiate its own.
#include "RibbonPolygonGroup.hpp"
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
    return group->configure(*reinterpret_cast<const RibbonGroupOptions*>(parameters), token);
}
}
