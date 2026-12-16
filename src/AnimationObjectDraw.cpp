#include "AnimationProtocol.hpp"
#include "Animation.hpp"

namespace th20 {

float SprtInf::rotation_y_value() const {
    return base.rotation.y;
}

void SprtInf::set_rotation_y(float angle) {
    base.rotation.y = angle;
    base.flags.state_flags |= anm_state_flag::rotation_dirty;
}

void SprtInf::set_rotation_y_forward(float angle) {
    set_rotation_y(angle);
}

void SprtInf::set_scale_x(float x) {
    base.scale.x = x;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}

void SprtInf::set_scale_y(float y) {
    base.scale.y = y;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}

} // namespace th20
