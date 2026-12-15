#include "NativeParticleGridGroup.hpp"
namespace th20 {
EffectChargePointInf::EffectChargePointInf(SprtInf* owner)
    : SprtFuncBaseInf(owner), particle_stages{}, unused_value(0.0f), emission_timer{} {}
}
