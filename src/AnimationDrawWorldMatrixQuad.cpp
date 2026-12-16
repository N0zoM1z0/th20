// Quad drawn through the full world matrix (anm_draw_mode::world_matrix_quad).
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "AnimationFile.hpp"
#include "SpriteVertices.hpp"
#include <d3dx9math.h>
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf*);
std::int32_t __fastcall graphics_enable_depth_writes(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
std::uint8_t __cdecl multiply_color_128_saturating(std::uint8_t,std::uint8_t);
union Mode8PackedColor { std::uint32_t word; AnimationColorChannels lanes; };
static_assert(sizeof(Mode8PackedColor)==4);
#define MODE8_ROTATE(axis, angle) { \
    if (static_cast<double>(angle)!=0.0) { \
        D3DXMatrixRotation##axis(reinterpret_cast<D3DXMATRIX*>(&rotation),angle); \
        D3DXMatrixMultiply(animation->transform_matrix.as_d3dx(), \
            animation->transform_matrix.as_d3dx(), \
            reinterpret_cast<const D3DXMATRIX*>(&rotation)); \
    } \
}

std::int32_t SprtCtrlInf::draw_world_matrix_quad(SprtInf* animation) {
    Matrix4 rotation;
    Matrix4 world;
    Matrix4 texture;
    if (!animation_draw_enabled(animation)) return -1;
    if ((animation->base.flags.state_flags & anm_state_flag::drawing_enabled)==0) return -1;
    if (animation->base.color_channels.alpha==0) return -1;
    if (this->quad_count) flush_draws();
    if (((animation->base.flags.state_flags >>anm_state_flag::depth_write_disabled_bit)&1u)!=0)
        graphics_disable_depth_writes(&process_graphics);
    else
        graphics_enable_depth_writes(&process_graphics);
    if (((animation->base.flags.state_flags>>anm_state_flag::keep_transform_matrix_bit)&1u)==0) {
        animation->transform_matrix=animation->base.size_matrix;
        animation->transform_matrix.elements[0][0]*=animation->base.scale.x*animation->base.secondary_scale.x;
        animation->transform_matrix.elements[1][1]*=animation->base.scale.y*animation->base.secondary_scale.y;
        animation->base.flags.state_flags &= ~anm_state_flag::scale_dirty;
        if (animation->base.flags.scale_mode==anm_scale_mode::window || animation->base.flags.scale_mode==anm_scale_mode::size_window) {
            animation->transform_matrix.elements[0][0]*=window_state.scale;
            animation->transform_matrix.elements[1][1]*=window_state.scale;
        } else if (animation->base.flags.scale_mode==anm_scale_mode::half_window || animation->base.flags.scale_mode==anm_scale_mode::size_half_window) {
            animation->transform_matrix.elements[0][0]*=window_state.scale*0.5f;
            animation->transform_matrix.elements[1][1]*=window_state.scale*0.5f;
        }
        FVector angles=animation->rotation_sum();
        switch (animation->base.flags.orientation_bits.rotation_order) {
        case anm_rotation_order::xyz:
            MODE8_ROTATE(X,angles.x);
            MODE8_ROTATE(Y,angles.y);
            MODE8_ROTATE(Z,angles.z);
            break;
        case anm_rotation_order::xzy:
            MODE8_ROTATE(X,angles.x);
            MODE8_ROTATE(Z,angles.z);
            MODE8_ROTATE(Y,angles.y);
            break;
        case anm_rotation_order::yxz:
            MODE8_ROTATE(Y,angles.y);
            MODE8_ROTATE(X,angles.x);
            MODE8_ROTATE(Z,angles.z);
            break;
        case anm_rotation_order::yzx:
            MODE8_ROTATE(Y,angles.y);
            MODE8_ROTATE(Z,angles.z);
            MODE8_ROTATE(X,angles.x);
            break;
        case anm_rotation_order::zxy:
            MODE8_ROTATE(Z,angles.z);
            MODE8_ROTATE(X,angles.x);
            MODE8_ROTATE(Y,angles.y);
            break;
        case anm_rotation_order::zyx:
            MODE8_ROTATE(Z,angles.z);
            MODE8_ROTATE(Y,angles.y);
            MODE8_ROTATE(X,angles.x);
            break;
        default:break;
        }
        animation->base.flags.state_flags &= ~anm_state_flag::rotation_dirty;
    }
    world=*reinterpret_cast<const Matrix4*>(animation->transform_matrix.as_d3dx());
    world.elements[3][0]=animation->base.position.x+animation->entity_position.x+
        animation->base.position_offset.x-animation->base.anchor_offset.x*
        animation->base.scale.x*animation->base.secondary_scale.x;
    world.elements[3][1]=animation->base.position.y+animation->entity_position.y+
        animation->base.position_offset.y-animation->base.anchor_offset.y*
        animation->base.scale.y*animation->base.secondary_scale.y;
    // Write the translation row of the world matrix in place.
    animation->transform_position(*reinterpret_cast<FVector*>(world.elements[3]));
    this->bind_native_texture_state(animation);
    Mode8PackedColor color;
    color.word=animation->base.flags.script_bits.color_mode != anm_color_mode::primary ? animation->base.secondary_color:animation->base.color;
    if (this->color_override) {
        color.lanes.red=multiply_color_128_saturating(color.lanes.red,this->draw_color.channels.red);
        color.lanes.green=multiply_color_128_saturating(color.lanes.green,this->draw_color.channels.green);
        color.lanes.blue=multiply_color_128_saturating(color.lanes.blue,this->draw_color.channels.blue);
        color.lanes.alpha=multiply_color_128_saturating(color.lanes.alpha,this->draw_color.channels.alpha);
    }

    if ((this->texture_factor_cache)!=color.word) {
        flush_draws();
        (this->texture_factor_cache)=color.word;
        process_graphics.get_device()->SetRenderState(D3DRS_TEXTUREFACTOR,(this->texture_factor_cache));
    }
    world.elements[3][2]=animation->base.position.z+animation->entity_position.z+animation->base.position_offset.z;
    process_graphics.get_device()->SetTransform(D3DTS_WORLD,reinterpret_cast<const D3DMATRIX*>(&world));
    SprtDataInf* sprite=animation->sprite_data();

    if ((this->texture_id)!=sprite->texture_id) {
        (this->texture_id)=sprite->texture_id;
        flush_draws();
        process_graphics.get_device()->SetTexture(0,
            this->texture_for_sprite((this->texture_id)));
    }

    if ((this->cached_sprite)!=sprite || animation->base.texture_offset_u!=0.0f ||
        animation->base.texture_offset_v!=0.0f ||
        animation->base.uv_scale.x!=1.0f || animation->base.uv_scale.y!=1.0f) {
        (this->cached_sprite)=sprite;
        texture=*reinterpret_cast<const Matrix4*>(animation->base.texture_matrix.as_d3dx());
        texture.elements[2][0]=animation->base.uv_corners[0].x+animation->base.texture_offset_u;
        texture.elements[2][1]=animation->base.uv_corners[0].y+animation->base.texture_offset_v;
        texture.elements[0][0]*=animation->base.uv_scale.x;
        texture.elements[1][1]*=animation->base.uv_scale.y;
        process_graphics.get_device()->SetTransform(D3DTS_TEXTURE0,reinterpret_cast<const D3DMATRIX*>(&texture));
    }

    if ((this->vertex_stream_cache)!=2) {
        process_graphics.get_device()->SetStreamSource(0,
            this->corner_vertex_buffer,0,0x14);
        process_graphics.get_device()->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
        (this->vertex_stream_cache)=2;
    }
    this->select_render_color_mode(anm_texture_combine_mode::modulate_texture_factor);
    const std::int32_t corner_index=animation->base.flags.vertical_anchor*3+animation->base.flags.horizontal_anchor;
    process_graphics.get_device()->DrawPrimitive(D3DPT_TRIANGLESTRIP,
        corner_index*4,2);
    return 0;
}
#undef MODE8_ROTATE
}
