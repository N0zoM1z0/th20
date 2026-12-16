// Rotated sprite corner projection. The nested scope after the Angle
// construction mirrors the original code layout.
// The 96-byte corner axis table is owned by AnimationCornerAxisTable.
#include "AnimationProtocol.hpp"
#include "AnimationCornerProjectionOwner.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "WindowState.hpp"
#include "Angle.hpp"
#include "ScalarMath.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
void __cdecl animation_shape_xy(FVector&,float,float,float,float,float,float);

void SprtCtrlInf::project_rotated_corners(
        SprtInf* animation, FVector* a, FVector* b, FVector* c, FVector* d) {
    SprtDataInf* const sprite=animation->sprite_data();
    Angle angle(animation->rotation_sum().z+sprite->rotation);
    {
    const float sine=scalar_math::sine(static_cast<float>(angle));
    const float cosine=scalar_math::cosine(static_cast<float>(angle));
    const float* x_offsets=quad_anchor_offsets[0].corners[animation->base.flags.horizontal_anchor];
    const float* y_offsets=quad_anchor_offsets[1].corners[animation->base.flags.vertical_anchor];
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
    float xs[4],ys[4];
    xs[0]=(x_offsets[0]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    ys[0]=(y_offsets[0]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    xs[1]=(x_offsets[1]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    ys[1]=(y_offsets[1]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    xs[2]=(x_offsets[2]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    ys[2]=(y_offsets[2]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    xs[3]=(x_offsets[3]*animation->base.sprite_size.x-offset_x)*sprite->scale_x*scale_x;
    ys[3]=(y_offsets[3]*animation->base.sprite_size.y-offset_y)*sprite->scale_y*scale_y;
    animation->position(*d);
    animation_shape_xy(*a,xs[0],ys[0],sine,cosine,d->x,d->y);
    animation_shape_xy(*b,xs[1],ys[1],sine,cosine,d->x,d->y);
    animation_shape_xy(*c,xs[2],ys[2],sine,cosine,d->x,d->y);
    animation_shape_xy(*d,xs[3],ys[3],sine,cosine,d->x,d->y);
    const float z=animation->base.position.z+animation->entity_position.z+animation->base.position_offset.z;
    d->z=z;
    c->z=z;
    b->z=z;
    a->z=z;
    }
}
}
