#include "NativeParticleGridGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t charge_point_allocator_label[];
extern template EffectChargePointInf* DiagnosticAllocator::allocate_object<
    EffectChargePointInf,SprtInf*>(const char*,SprtInf*);
std::int32_t __cdecl create_particle_grid(SprtInf* animation,
                                                 const EffectParameters* parameters, std::int32_t token) {
    EffectChargePointInf* group=process_allocator->allocate_object<
        EffectChargePointInf,SprtInf*>(
        reinterpret_cast<const char*>(charge_point_allocator_label),
        animation);
    return group->configure(parameters->position,token);
}
}
