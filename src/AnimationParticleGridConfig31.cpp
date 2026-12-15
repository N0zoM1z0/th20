#include "NativeParticleGridGroup.hpp"
namespace th20 {
std::int32_t EffectChargePointInf::configure(
        const FVector& unused_position, std::int32_t unused_token) {
    emission_timer = 0;
    return 0;
}
}
