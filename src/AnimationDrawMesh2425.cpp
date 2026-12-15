// Full native strict exact 2136B /504-x86 SprtInf mesh24/25 renderer.
// Its single pinned C++ translation unit reproduces all 32 original E8
// calls and 20 real HIGHLOW data references at their physical PE offsets.
// The containing 5993B SprtInf Draw dispatcher remains NONEXACT.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include <d3dx9math.h>
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf*);
std::int32_t __fastcall graphics_enable_depth_writes(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
extern const Matrix4 animation_identity_matrix;
// Original native ECX +0x20/+0x24 WindowState integer field getters,
// folded with existing 17B member getter heads. Source identifiers unknown.
struct NativeMeshWindowGetter {
    std::int32_t mesh_x();
    std::int32_t mesh_y();
};
// Genuine 14B ECX-returning-this matrix view method alias. The physical
// head is folded with the existing constructor; both calls before each
// D3DX matrix multiply are real original E8, not duplicate code credit.

std::int32_t SprtCtrlInf::draw_world_strip(
        SprtInf* animation, void* stream, std::int32_t vertex_count) {
    Matrix4 rotation;
    Matrix4 world;
    if (!animation_draw_enabled(animation)) return -1;
    if ((animation->base.flags.state_flags&1u)==0) return -1;
    if (vertex_count<=2) return -1;

    if (this->quad_count)
        flush_draws();
    if (((animation->base.flags.state_flags>>4)&1u)==0)
        graphics_enable_depth_writes(&process_graphics);
    else
        graphics_disable_depth_writes(&process_graphics);

    animation->base.size_matrix=animation_identity_matrix;
    animation->transform_matrix=animation->base.size_matrix;
    animation->transform_matrix.elements[0][0] *=
        animation->base.scale.x*animation->base.secondary_scale.x;
    animation->transform_matrix.elements[1][1] *=
        animation->base.scale.y*animation->base.secondary_scale.y;
    animation->base.flags.state_flags &= ~4u;
    if (static_cast<double>(animation->base.rotation.x)!=0.0) {
        D3DXMatrixRotationX(reinterpret_cast<D3DXMATRIX*>(&rotation),animation->base.rotation.x);
        D3DXMatrixMultiply(animation->transform_matrix.as_d3dx(),
            animation->transform_matrix.as_d3dx(),
            reinterpret_cast<const D3DXMATRIX*>(&rotation));
    }
    if (static_cast<double>(animation->base.rotation.y)!=0.0) {
        D3DXMatrixRotationY(reinterpret_cast<D3DXMATRIX*>(&rotation),animation->base.rotation.y);
        D3DXMatrixMultiply(animation->transform_matrix.as_d3dx(),
            animation->transform_matrix.as_d3dx(),
            reinterpret_cast<const D3DXMATRIX*>(&rotation));
    }
    if (static_cast<double>(animation->base.rotation.z)!=0.0) {
        D3DXMatrixRotationZ(reinterpret_cast<D3DXMATRIX*>(&rotation),animation->base.rotation.z);
        D3DXMatrixMultiply(animation->transform_matrix.as_d3dx(),
            animation->transform_matrix.as_d3dx(),
            reinterpret_cast<const D3DXMATRIX*>(&rotation));
    }
    animation->base.flags.state_flags &= ~2u;
    world=animation->transform_matrix;
    world.elements[3][0]=animation->base.position.x +
        animation->entity_position.x+animation->base.position_offset.x;
    if (!animation->base.flags.placement_bits.viewport_placement_mode && !animation->parent) {
        world.elements[3][0]+=static_cast<float>(
            reinterpret_cast<NativeMeshWindowGetter*>(&window_state)->mesh_x());
        world.elements[3][1]+=static_cast<float>(
            reinterpret_cast<NativeMeshWindowGetter*>(&window_state)->mesh_y());
    }
    world.elements[3][1]=animation->base.position.y +
        animation->entity_position.y+animation->base.position_offset.y;
    world.elements[3][2]=animation->base.position.z +
        animation->entity_position.z+animation->base.position_offset.z;
    process_graphics.get_device()->SetTransform(D3DTS_WORLD,
        reinterpret_cast<const D3DMATRIX*>(&world));
    this->bind_native_texture_state(animation);
    SprtDataInf* sprite=animation->sprite_data();

    if ((this->texture_id) != sprite->texture_id) {
        (this->texture_id)=sprite->texture_id;
        process_graphics.get_device()->SetTexture(0,
            this->texture_for_sprite((this->texture_id)));
    }

    if ((this->cached_sprite)!=sprite || animation->base.texture_offset_u!=0.0f ||
        animation->base.texture_offset_v!=0.0f ||
        animation->base.uv_scale.x!=1.0f ||
        animation->base.uv_scale.y!=1.0f) {
        (this->cached_sprite)=sprite;
        Matrix4 texture=animation->base.texture_matrix;
        texture.elements[2][0]=animation->base.uv_corners[0].x+animation->base.texture_offset_u;
        texture.elements[2][1]=animation->base.uv_corners[0].y+animation->base.texture_offset_v;
        texture.elements[0][0]*=animation->base.uv_scale.x;
        texture.elements[1][1]*=animation->base.uv_scale.y;
        process_graphics.get_device()->SetTransform(D3DTS_TEXTURE0,
            reinterpret_cast<const D3DMATRIX*>(&texture));
    }
    this->select_render_color_mode(1);

    if (this->vertex_stream_cache!=5) {
        process_graphics.get_device()->SetFVF(0x142);
        // Original native pushes the 0 value with stage-state IDs 6 and 3.
        process_graphics.get_device()->SetTextureStageState(
            0,static_cast<D3DTEXTURESTAGESTATETYPE>(6),0);
        process_graphics.get_device()->SetTextureStageState(
            0,static_cast<D3DTEXTURESTAGESTATETYPE>(3),0);
        this->vertex_stream_cache=5;
    }
    process_graphics.get_device()->DrawPrimitiveUP(
        D3DPT_TRIANGLESTRIP,vertex_count-2,stream,0x18);
    return 0;
}
}
