// Rotated 3D quad with fog (anm_draw_mode::rotated_3d_quad_fog, 0x00441C00): D3DX transform, vector depth, per-lane
// fog color interpolation and quad submission.
#include "AnimationProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationDepthMath.hpp"
#include "Animation.hpp"
#include "EnemyState.hpp"
#include "Graphics.hpp"
#include "SpriteVertices.hpp"
#include <d3dx9math.h>
#include <cstddef>
#include <cstdint>

namespace th20 {

#if defined(_M_IX86)
static_assert(sizeof(EnemyBounds)==0x10);
static_assert(sizeof(D3DXVECTOR4)==0x10);
static_assert(sizeof(D3DXVECTOR3)==0x0c);
static_assert(sizeof(D3DXMATRIX)==0x40);
static_assert(offsetof(Graphics,current_viewport)==0xB00);
static_assert(offsetof(ViewportState,fog)==0x150);
static_assert(offsetof(FogValue,packed)==0x18);
static_assert(offsetof(sprtVERTEXC,color)==0x10);
static_assert(sizeof(sprtVERTEXC)==0x1c);
#endif

union Mode7PackedColor {
    std::uint32_t word;
    AnimationColorChannels channels;
};
static_assert(sizeof(Mode7PackedColor)==4);

std::int32_t SprtCtrlInf::draw_rotated_3d_quad_fog(SprtInf* animation) {
    // Member call to the mode 7 preparation at 0x00441430.
    prepare_rotated_3d_quad(animation);

    // 0x004398D0 is the four-float zero constructor of EnemyBounds, so the
    // projected corners use that type. The same 16-byte value receives the
    // four-lane D3DX transform result. The original type name of these
    // locals is unknown.
    EnemyBounds projected[4];
    FVector relative;
    const float fog_range = process_graphics.current_viewport->fog.near_distance -
                            process_graphics.current_viewport->fog.far_distance;
    Mode7PackedColor selected;
    selected.word = animation->base.flags.script_bits.color_mode != anm_color_mode::primary ?
        animation->base.secondary_color : animation->base.color;

    for (std::int32_t i=0; i<4; ++i) {
        D3DXVec3Transform(
            reinterpret_cast<D3DXVECTOR4*>(&projected[i]),
            reinterpret_cast<const D3DXVECTOR3*>(&corners[i].position),
            reinterpret_cast<const D3DXMATRIX*>(&matrix));
        relative.x=projected[i].x-process_graphics.current_viewport->position.x;
        relative.y=projected[i].y-process_graphics.current_viewport->position.y;
        relative.z=projected[i].width-process_graphics.current_viewport->position.z;
        float depth=animation_depth(relative);
        if (depth > process_graphics.current_viewport->fog.near_distance) {
            depth=(process_graphics.current_viewport->fog.near_distance-depth)/fog_range;
            if (depth >= 1.0f) {
                screen_quad_vertices[i].color=process_graphics.current_viewport->fog.packed;
                screen_quad_vertices[i].channels.alpha=selected.channels.alpha;
            } else {
                screen_quad_vertices[i].channels.blue=static_cast<std::uint8_t>(
                    selected.channels.blue-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                        (static_cast<float>(selected.channels.blue)-
                         process_graphics.current_viewport->fog.channels[0])*depth)));
                screen_quad_vertices[i].channels.green=static_cast<std::uint8_t>(
                    selected.channels.green-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                        (static_cast<float>(selected.channels.green)-
                         process_graphics.current_viewport->fog.channels[1])*depth)));
                screen_quad_vertices[i].channels.red=static_cast<std::uint8_t>(
                    selected.channels.red-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                        (static_cast<float>(selected.channels.red)-
                         process_graphics.current_viewport->fog.channels[2])*depth)));
                screen_quad_vertices[i].channels.alpha=selected.channels.alpha;
            }
        } else {
            screen_quad_vertices[i].color=selected.word;
        }
    }
    const auto result=render_quad(animation,2);
    screen_quad_vertices[3].reciprocal_w=1.0f;
    screen_quad_vertices[2].reciprocal_w=1.0f;
    screen_quad_vertices[1].reciprocal_w=1.0f;
    screen_quad_vertices[0].reciprocal_w=1.0f;
    return result;
}
} // namespace th20
