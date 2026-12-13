#include "NativeParticleGridGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include <cstdint>
namespace th20 {
extern const std::uint8_t native_particle_grid_marker_56ec30[];
extern template NativeParticleGridGroup* DiagnosticAllocator::allocate_object<
    NativeParticleGridGroup,Animation*>(const char*,Animation*);
std::int32_t __cdecl create_particle_grid_45d000(Animation* animation,
                                                 const EffectParameters* parameters, std::int32_t token) {
    NativeParticleGridGroup* group=process_allocator->allocate_object<
        NativeParticleGridGroup,Animation*>(
        reinterpret_cast<const char*>(native_particle_grid_marker_56ec30),
        animation);
    return group->configure_45cfe0(parameters->vector_00,token);
}
}
