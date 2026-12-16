// Sprite corner projection using two 3x4 anchor-offset tables, indexed by
// the horizontal and vertical anchor modes. The receiver is unused.
#include "AnimationProtocol.hpp"
#include "AnimationCornerProjectionOwner.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "WindowState.hpp"
#include "Vector3.hpp"
#include <cstdint>

namespace th20 {

void SprtCtrlInf::project_axis_aligned_corners(
        SprtInf* animation, FVector* a, FVector* b, FVector* c, FVector* d) {
    const float* x_offsets=quad_anchor_offsets[0].corners[animation->base.flags.horizontal_anchor];
    const float* y_offsets=quad_anchor_offsets[1].corners[animation->base.flags.vertical_anchor];
    SprtDataInf* const sprite=animation->sprite_data();
    const float offset_x=sprite->pivot_x-animation->base.anchor_offset.x;
    const float offset_y=sprite->pivot_y-animation->base.anchor_offset.y;
    float scale_x=animation->base.scale.x*animation->base.secondary_scale.x;
    float scale_y=animation->base.scale.y*animation->base.secondary_scale.y;
    if (animation->parent && ((animation->base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1)==0) {
        scale_x=animation->parent->base.scale.x*animation->parent->base.secondary_scale.x*scale_x;
        scale_y=animation->parent->base.scale.y*animation->parent->base.secondary_scale.y*scale_y;
    }
    if (animation->base.flags.scale_mode==anm_scale_mode::window || animation->base.flags.scale_mode==anm_scale_mode::size_window) {
        scale_x=scale_x*window_state.scale;
        scale_y=scale_y*window_state.scale;
    } else if (animation->base.flags.scale_mode==anm_scale_mode::half_window || animation->base.flags.scale_mode==anm_scale_mode::size_half_window) {
        scale_x=window_state.scale*0.5f*scale_x;
        scale_y=window_state.scale*0.5f*scale_y;
    }
    a->x=(x_offsets[0]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    a->y=(y_offsets[0]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    b->x=(x_offsets[1]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    b->y=(y_offsets[1]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    c->x=(x_offsets[2]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    c->y=(y_offsets[2]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    d->x=(x_offsets[3]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    d->y=(y_offsets[3]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    animation->position(corner_projection_origin);
    *a+=corner_projection_origin;
    *b+=corner_projection_origin;
    *c+=corner_projection_origin;
    *d+=corner_projection_origin;
    const float z=animation->base.position.z+animation->entity_position.z+animation->base.position_offset.z;
    d->z=z;
    c->z=z;
    b->z=z;
    a->z=z;
}
}
