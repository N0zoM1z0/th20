#include "AnimationProtocol.hpp"
#include "Animation.hpp"

namespace th20 {

void SprtInf::set_base_position_x(float x) {
    base.position.x = x;
}

void SprtInf::set_base_position_y(float y) {
    base.position.y = y;
}

void SprtInf::set_sprite_size(float width, float height) {
    base.sprite_size.x = width;
    base.sprite_size.y = height;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}

} // namespace th20
