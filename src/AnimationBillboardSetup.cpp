// Billboard screen projection, shared by draw modes billboard and
// billboard_fog, using a 2x3x4 corner offset table.
#include "AnimationCornerProjectionOwner.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationProjectionMath.hpp"
#include "Animation.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "SpriteVertices.hpp"
#include "ScalarMath.hpp"
#include <d3dx9math.h>
#include <cstdint>

namespace th20 {
extern const Matrix4 animation_identity_matrix;

std::int32_t SprtCtrlInf::prepare_billboard(SprtInf* animation) {
    const float angle=animation->rotation_sum().z;
    const float sine=scalar_math::sine(angle);
    const float cosine=scalar_math::cosine(angle);
    TransformMatrix world;
    D3DXVECTOR3 projected_zero;
    D3DXVECTOR3 projected_view;
    D3DXVECTOR3 delta_projected;
    FVector zero(0.0f,0.0f,0.0f);
    world=reinterpret_cast<const TransformMatrix&>(animation_identity_matrix);
    world.elements[3][0]=animation->base.position.x+animation->entity_position.x+animation->base.position_offset.x;
    world.elements[3][1]=animation->base.position.y+animation->entity_position.y+animation->base.position_offset.y;
    world.elements[3][2]=animation->base.position.z+animation->entity_position.z+animation->base.position_offset.z;
    D3DXVec3Project(&projected_zero,reinterpret_cast<const D3DXVECTOR3*>(&zero),
        reinterpret_cast<const D3DVIEWPORT9*>(&process_graphics.current_viewport->viewport),
        reinterpret_cast<const D3DXMATRIX*>(&process_graphics.current_viewport->projection),
        reinterpret_cast<const D3DXMATRIX*>(&process_graphics.current_viewport->view),
        reinterpret_cast<const D3DXMATRIX*>(&world));
    if (0.0f>projected_zero.z || projected_zero.z>1.0f) return -1;
    // Successful projection runs in its own inner scope, which affects the
    // emitted code.
    {
    D3DXVec3Project(&projected_view,
        reinterpret_cast<const D3DXVECTOR3*>(&process_graphics.current_viewport->right),
        reinterpret_cast<const D3DVIEWPORT9*>(&process_graphics.current_viewport->viewport),
        reinterpret_cast<const D3DXMATRIX*>(&process_graphics.current_viewport->projection),
        reinterpret_cast<const D3DXMATRIX*>(&process_graphics.current_viewport->view),
        reinterpret_cast<const D3DXMATRIX*>(&world));
    *reinterpret_cast<FVector*>(&delta_projected) =
        *reinterpret_cast<const FVector*>(&projected_view) -
        *reinterpret_cast<const FVector*>(&projected_zero);
    const float distance=animation_vector3_length(*reinterpret_cast<const FVector*>(&delta_projected));
    // scaled_half is reused for the x offset after scaling; a separate local
    // would change the stack layout.
    float scaled_half=distance*0.5f;
    const float scale_x=scaled_half*animation->base.sprite_size.x*animation->base.scale.x*animation->base.secondary_scale.x;
    const float scale_y=scaled_half*animation->base.sprite_size.y*animation->base.scale.y*animation->base.secondary_scale.y;
    scaled_half=projected_zero.x;
    const float offset_y=projected_zero.y;
    screen_quad_vertices[3].position.z=projected_zero.z;
    screen_quad_vertices[2].position.z=projected_zero.z;
    screen_quad_vertices[1].position.z=projected_zero.z;
    screen_quad_vertices[0].position.z=projected_zero.z;
    // Offset table layout: [2 axes][3 modes][4 corners], with a 0x30-byte
    // axis stride and a 0x10-byte mode stride.
    const float* x_offsets=quad_anchor_offsets[0].corners[animation->base.flags.horizontal_anchor];
    const float* y_offsets=quad_anchor_offsets[1].corners[animation->base.flags.vertical_anchor];
    transform_projected_xy(reinterpret_cast<Vector2*>(&screen_quad_vertices[0].position),
        x_offsets[0]*scale_x,y_offsets[0]*scale_y,sine,cosine,scaled_half,offset_y);
    transform_projected_xy(reinterpret_cast<Vector2*>(&screen_quad_vertices[1].position),
        x_offsets[1]*scale_x,y_offsets[1]*scale_y,sine,cosine,scaled_half,offset_y);
    transform_projected_xy(reinterpret_cast<Vector2*>(&screen_quad_vertices[2].position),
        x_offsets[2]*scale_x,y_offsets[2]*scale_y,sine,cosine,scaled_half,offset_y);
    transform_projected_xy(reinterpret_cast<Vector2*>(&screen_quad_vertices[3].position),
        x_offsets[3]*scale_x,y_offsets[3]*scale_y,sine,cosine,scaled_half,offset_y);
    }
    return 0;
}
} // namespace th20
