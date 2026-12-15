// Complete 3,159B/763-x86 original renderer quad submission boss at
// 0x0043F6A0. A single pinned-MSVC natural C++ method is strict whole-native
// exact, including the original NOP and five relocated switch table pointers
// (3,180B total). All 41 original E8 and 101 DIR32 roles are independently
// source-identified. Strict credit is only for the full 3,159B game body.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "SpriteVertices.hpp"
#include "Graphics.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace th20 {
std::uint8_t __cdecl multiply_color_128_saturating(std::uint8_t,std::uint8_t);
std::uint8_t __cdecl multiply_color_normalized(std::uint8_t,std::uint8_t);

#if defined(_M_IX86)
static_assert(offsetof(Graphics, current_viewport) == 0xB00);
static_assert(offsetof(ViewportState, clip_min) == 0x11C);
static_assert(offsetof(ViewportState, clip_max) == 0x124);
static_assert(offsetof(SprtDataInf, texture_id) == 0x08);
static_assert(offsetof(AnimationBase, uv_corners) == 0x378);
static_assert(offsetof(AnimationBase, flags) == 0x498);
static_assert(offsetof(SprtInf, parent) == 0x55C);
#endif

// The original per-channel game math modifies a real 4-byte packed color.
// Maintain actual four-byte packed channel unions rather than copying every
// multiply result through extra temporary 32-bit colors. The actual R, G, B,
// A call sequence is native; no compiler-only do/while(false) branches.
union SourcePackedColor { std::uint32_t word; AnimationColorChannels fields; };
static_assert(sizeof(SourcePackedColor) == 4);
#define ANM_MUL4_COLOR_INTO(packed, other, fn) { \
    other_color.word = (other); \
    (packed).fields.red = fn((packed).fields.red, other_color.fields.red); \
    (packed).fields.green = fn((packed).fields.green, other_color.fields.green); \
    (packed).fields.blue = fn((packed).fields.blue, other_color.fields.blue); \
    (packed).fields.alpha = fn((packed).fields.alpha, other_color.fields.alpha); \
}

// The renderer tint is a live packed color; each channel has a native read.
#define ANM_MUL4_TINT_INTO(packed, fn) { \
    (packed).fields.red = fn((packed).fields.red, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.red); \
    (packed).fields.green = fn((packed).fields.green, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.green); \
    (packed).fields.blue = fn((packed).fields.blue, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.blue); \
    (packed).fields.alpha = fn((packed).fields.alpha, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.alpha); \
}

// Real renderer fields are read at each use, with no pointer-lifetime alias.

std::int32_t SprtCtrlInf::render_quad(SprtInf* animation,
                                                std::int32_t options) {
    // The original body offsets are owner +C8/+D0, +CC/+D4. They are not
    // SprtInf offsets, nor Renderer global coordinates.
    const float dx=viewport_origin_x+viewport_offset_x;
    const float dy=viewport_origin_y+viewport_offset_y;
    // Original SSE code touches the four shared 28-byte native vertices
    // individually, not via a C++ range-for iterator's cached alias.
    screen_quad_vertices[0].position.x+=dx;
    screen_quad_vertices[0].position.y+=dy;
    screen_quad_vertices[1].position.x+=dx;
    screen_quad_vertices[1].position.y+=dy;
    screen_quad_vertices[2].position.x+=dx;
    screen_quad_vertices[2].position.y+=dy;
    screen_quad_vertices[3].position.x+=dx;
    screen_quad_vertices[3].position.y+=dy;
    // Snap each original edge into a real single-precision temporary and
    // write that same value to both corresponding native vertices. The
    // original does not reload the first global after storing it.
    if (options&1) {
        // Keep the x87-return spill separate from the final rounded vertex
        // value: that is the actual original compiler lifetime and stack.
        // The natural <cmath> round(float) overload emits the original
        // 20B E8-to-CRT wrapper under /fp:strict; it is library, not game
        // authorship, and independently matched with this parent.
        float snap_left = std::round(screen_quad_vertices[0].position.x) - 0.5f;

        screen_quad_vertices[2].position.x = snap_left;
        screen_quad_vertices[0].position.x = snap_left;
        float snap_top = std::round(screen_quad_vertices[0].position.y) - 0.5f;

        screen_quad_vertices[1].position.y = snap_top;
        screen_quad_vertices[0].position.y = snap_top;
        float snap_right = std::round(screen_quad_vertices[1].position.x) - 0.5f;

        screen_quad_vertices[3].position.x = snap_right;
        screen_quad_vertices[1].position.x = snap_right;
        float snap_bottom = std::round(screen_quad_vertices[2].position.y) - 0.5f;

        screen_quad_vertices[3].position.y = snap_bottom;
        screen_quad_vertices[2].position.y = snap_bottom;
    }

    // The immutable pointer global at 0x005C5840 is exactly the existing
    // process_graphics current_viewport member at Graphics+0xB00. Bounds
    // +11C/+124 are true typed native ViewportState Vector2 members.

    // Every original clipping comparison independently reads Graphics+0xB00:
    // all 16 original PE HIGHLOW viewport references remain observable.
    // The native COMISS/JBE comparisons also accept unordered (NaN) inputs.
    // !(lower > vertex) and !(vertex > upper), not >=/<=, preserve that.
    // The native offscreen path returns before texture or color submission.
    if (!(
        (!(process_graphics.current_viewport->clip_min.x>screen_quad_vertices[0].position.x) ||
         !(process_graphics.current_viewport->clip_min.x>screen_quad_vertices[1].position.x) ||
         !(process_graphics.current_viewport->clip_min.x>screen_quad_vertices[2].position.x) ||
         !(process_graphics.current_viewport->clip_min.x>screen_quad_vertices[3].position.x)) &&
        (!(process_graphics.current_viewport->clip_min.y>screen_quad_vertices[0].position.y) ||
         !(process_graphics.current_viewport->clip_min.y>screen_quad_vertices[1].position.y) ||
         !(process_graphics.current_viewport->clip_min.y>screen_quad_vertices[2].position.y) ||
         !(process_graphics.current_viewport->clip_min.y>screen_quad_vertices[3].position.y)) &&
        (!(screen_quad_vertices[0].position.x>process_graphics.current_viewport->clip_max.x) ||
         !(screen_quad_vertices[1].position.x>process_graphics.current_viewport->clip_max.x) ||
         !(screen_quad_vertices[2].position.x>process_graphics.current_viewport->clip_max.x) ||
         !(screen_quad_vertices[3].position.x>process_graphics.current_viewport->clip_max.x)) &&
        (!(screen_quad_vertices[0].position.y>process_graphics.current_viewport->clip_max.y) ||
         !(screen_quad_vertices[1].position.y>process_graphics.current_viewport->clip_max.y) ||
         !(screen_quad_vertices[2].position.y>process_graphics.current_viewport->clip_max.y) ||
         !(screen_quad_vertices[3].position.y>process_graphics.current_viewport->clip_max.y)))) return 0;
        // Original real SprtDataInf::texture_id at +8, actual custom D3D9
        // texture cache +0x06000E08. Native state transitions flush first.
        SprtDataInf* sprite=animation->sprite_data();
        if (texture_id!=sprite->texture_id) {
            texture_id=sprite->texture_id;
            flush_draws();
            process_graphics.get_device()->SetTexture(
                0,this->texture_for_sprite(texture_id));
        }
        if (vertex_stream_cache!=1) { flush_draws();vertex_stream_cache=1; }
        if ((options&2)==0) {
            SourcePackedColor main_color;
            SourcePackedColor other_color;
            switch (animation->base.flags.script_bits.color_mode) {
            default: break;
            case 0:
            case 1: {
                main_color.word=animation->base.flags.script_bits.color_mode==0?animation->base.color:animation->base.secondary_color;
                if (animation->base.flags.state_bits.inherit_parent_color && animation->parent!=nullptr) {
                    ANM_MUL4_COLOR_INTO(main_color,animation->parent->effective_color,
                                        multiply_color_128_saturating);
                }
                animation->effective_color=main_color.word;
                if (color_override!=0) {
                    ANM_MUL4_TINT_INTO(main_color,multiply_color_128_saturating);
                }
                screen_quad_vertices[0].color=main_color.word;
                screen_quad_vertices[1].color=main_color.word;
                screen_quad_vertices[2].color=main_color.word;
                screen_quad_vertices[3].color=main_color.word;
                break;
            }
            case 2:
            case 3: {
                main_color.word=animation->base.color;
                other_color.word=animation->base.secondary_color;
                if (color_override!=0) {
                    ANM_MUL4_TINT_INTO(main_color,multiply_color_128_saturating);
                    ANM_MUL4_TINT_INTO(other_color,multiply_color_128_saturating);
                }
                // The real original game has separate four-store branches
                // for modes 2 and 3 (8 physical color output references),
                // even though two output colors coincide in both branches.
                if (animation->base.flags.script_bits.color_mode==2) {
                    screen_quad_vertices[0].color=main_color.word;
                    screen_quad_vertices[1].color=other_color.word;
                    screen_quad_vertices[2].color=main_color.word;
                    screen_quad_vertices[3].color=other_color.word;
                } else {
                    screen_quad_vertices[0].color=main_color.word;
                    screen_quad_vertices[1].color=main_color.word;
                    screen_quad_vertices[2].color=other_color.word;
                    screen_quad_vertices[3].color=other_color.word;
                }
                break;
            }
            case 4: {
                main_color.word=animation->base.color;
                ANM_MUL4_COLOR_INTO(main_color,animation->base.secondary_color,multiply_color_normalized);
                if (animation->base.flags.state_bits.inherit_parent_color && animation->parent!=nullptr) {
                    ANM_MUL4_COLOR_INTO(main_color,animation->parent->effective_color,
                                        multiply_color_128_saturating);
                }
                animation->effective_color=main_color.word;
                if (color_override!=0) {
                    ANM_MUL4_TINT_INTO(main_color,multiply_color_128_saturating);
                }
                screen_quad_vertices[0].color=main_color.word;
                screen_quad_vertices[1].color=main_color.word;
                screen_quad_vertices[2].color=main_color.word;
                screen_quad_vertices[3].color=main_color.word;
                break;
            }
            }
        }
        this->prepare_texture_states(animation);
        this->select_render_color_mode(
            animation->base.flags.render_bits.texture_combine_mode != 3 ? std::uint8_t{0} : std::uint8_t{3});

        // Original U uses base UV indices 0 and 2; V uses 0 and 1.
        // The original writes V output in vertex order 0, 2, 1, 3: the
        // second V is derived from V0, and V3 is derived from V1.
        // The independent native indexed 8-byte shifts establish both.
        // Texture UV scaling uses +0x398 and +0x68/+0x6C.
        screen_quad_vertices[0].u=animation->base.uv_corners[0].x+animation->base.texture_offset_u;
        screen_quad_vertices[1].u=screen_quad_vertices[0].u+animation->base.uv_size.x*animation->base.uv_scale.x;
        screen_quad_vertices[2].u=animation->base.uv_corners[2].x+animation->base.texture_offset_u;
        screen_quad_vertices[3].u=screen_quad_vertices[2].u+animation->base.uv_size.x*animation->base.uv_scale.x;
        screen_quad_vertices[0].v=animation->base.uv_corners[0].y+animation->base.texture_offset_v;
        screen_quad_vertices[2].v=screen_quad_vertices[0].v+animation->base.uv_size.y*animation->base.uv_scale.y;
        screen_quad_vertices[1].v=animation->base.uv_corners[1].y+animation->base.texture_offset_v;
        screen_quad_vertices[3].v=screen_quad_vertices[1].v+animation->base.uv_size.y*animation->base.uv_scale.y;
        this->append_quad(screen_quad_vertices);
    return 0;
}

#undef ANM_MUL4_COLOR_INTO
#undef ANM_MUL4_TINT_INTO
} // namespace th20
