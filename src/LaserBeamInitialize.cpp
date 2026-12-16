#include "GameplayProtocol.hpp"
#include "LaserBeamInf.hpp"

namespace th20 {

void __fastcall set_animation_blend_additive(SprtInf* animation);

std::int32_t LaserBeamInf::initialize_laser(const void* input) {
    parameters=*static_cast<const BeamLaserParameters*>(input);
    state=3;
    kind=laser_kind::beam;
    position=parameters.position;
    select_context(parameters.view_index);
    length=parameters.length;
    angle=parameters.angle;
    color_index=parameters.color;
    handle=parameters.handle;
    for (std::int32_t index=0;index<0x200;++index)
        unread_length_samples[index]=length;
    width=1.0f;
    unread_scalar=0.0f;
    body_animation.reset();
    set_animation_blend_additive(&body_animation);
    return 0;
}

} // namespace th20
