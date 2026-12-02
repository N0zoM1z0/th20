#include "SoundInf.hpp"
namespace th20 {
extern const float sound_pan_scale,sound_pan_range;
void SoundEffectChannel::set_pan(std::int32_t value) { buffer->SetPan(value); }
void SoundInf::set_effect_pan_at(std::int32_t id,float position) {
    const auto pan=static_cast<std::int32_t>(position*sound_pan_scale/sound_pan_range);
    auto& channels=effects;
    channels[id].set_pan(pan);
}
void SoundInf::cancel_effect(std::int32_t id) {
    if (id<0) {
        for (std::int32_t index=0;index<90;++index) effects[index].stop();
    } else {
        std::int32_t index=0;
        for (auto& request:requests) {
            if (request.id<0) break;
            if (request.id==id) { request.count=-1; return; }
            ++index;
        }
        if (index>=12) return;
        requests[index].id=id;
        requests[index].count=-1;
    }
}
}
