#include "NativeParticleGridGroup.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t EffectChargePointInf::on_release() {
    for (std::int32_t index=0; index<200; ++index) {
        SprtInf* const resolved=particles[index].resolve();
        if (!resolved) continue;
        resolved->stop();
    }
    return 0;
}
}
