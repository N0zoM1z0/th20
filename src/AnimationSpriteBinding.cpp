#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {

std::int32_t SprtGroupInf::initialize_sprite(SprtInf* animation, std::int32_t index) {
    animation->reset();
    animation->clear_pending_fields();
    animation->base.sprite_file_id = id;
    return apply_sprite(animation, index);
}

void SprtInf::select_sprite(std::int32_t index) {
    SprtDataInf* sprite = sprite_data(index);
    base.sprite_index = index;
    base.uv_corners[0].x = base.uv_corners[2].x = sprite->u0;
    base.uv_corners[1].x = base.uv_corners[3].x = sprite->u1;
    base.uv_corners[0].y = base.uv_corners[1].y = sprite->v0;
    base.uv_corners[2].y = base.uv_corners[3].y = sprite->v1;
    base.uv_size.x = base.uv_corners[1].x - base.uv_corners[0].x;
    base.uv_size.y = base.uv_corners[2].y - base.uv_corners[0].y;
}

void SprtInf::set_width(float value) {
    base.sprite_size.x = value;
    base.flags.state_flags |= anm_state_flag::scale_dirty;
}

void SprtInf::set_position_x(float x) { entity_position.x = x; }
void SprtInf::set_position_y(float y) { entity_position.y = y; }

} // namespace th20
