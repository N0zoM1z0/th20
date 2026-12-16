// Particle-grid virtual event handler. Event 1 advances the group's emission
// timer by 300 frames.
#include "AnimationProtocol.hpp"
#include "ParticleGridGroup.hpp"

namespace th20 {
std::int32_t EffectChargePointInf::interrupt(std::int32_t event) {
    switch (event) {
    case effect_charge_point_event::close:
        emission_timer += 300;
        break;
    default:
        break;
    }
    return 0;
}
}
