// Renderer quad submission (0x0043F6A0).
#include "AnimationProtocol.hpp"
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

// Per-channel color math works in place on four-byte packed colors and calls
// the channel function in R, G, B, A order.
union SourcePackedColor { std::uint32_t word; AnimationColorChannels fields; };
static_assert(sizeof(SourcePackedColor) == 4);
#define ANM_MUL4_COLOR_INTO(packed, other, fn) { \
    other_color.word = (other); \
    (packed).fields.red = fn((packed).fields.red, other_color.fields.red); \
    (packed).fields.green = fn((packed).fields.green, other_color.fields.green); \
    (packed).fields.blue = fn((packed).fields.blue, other_color.fields.blue); \
    (packed).fields.alpha = fn((packed).fields.alpha, other_color.fields.alpha); \
}

// The renderer tint is a live packed color; each channel is read separately.
#define ANM_MUL4_TINT_INTO(packed, fn) { \
    (packed).fields.red = fn((packed).fields.red, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.red); \
    (packed).fields.green = fn((packed).fields.green, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.green); \
    (packed).fields.blue = fn((packed).fields.blue, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.blue); \
    (packed).fields.alpha = fn((packed).fields.alpha, reinterpret_cast<const SourcePackedColor*>(&draw_color)->fields.alpha); \
}

// Renderer fields are re-read at each use.

std::int32_t SprtCtrlInf::render_quad(SprtInf* animation,
                                                std::int32_t options) {
    // These are owner offsets +0xC8/+0xD0 and +0xCC/+0xD4, not SprtInf
    // offsets or Renderer global coordinates.
    const float dx=viewport_origin_x+viewport_offset_x;
    const float dy=viewport_origin_y+viewport_offset_y;
    // Each of the four shared 28-byte vertices is updated individually.
    screen_quad_vertices[0].position.x+=dx;
    screen_quad_vertices[0].position.y+=dy;
    screen_quad_vertices[1].position.x+=dx;
    screen_quad_vertices[1].position.y+=dy;
    screen_quad_vertices[2].position.x+=dx;
    screen_quad_vertices[2].position.y+=dy;
    screen_quad_vertices[3].position.x+=dx;
    screen_quad_vertices[3].position.y+=dy;
    // Snap each edge into a single-precision temporary and write that value
    // to both matching vertices; the first global is not reloaded after the
    // store.
    if (options&1) {
        // The x87 return value is spilled separately from the final rounded
        // vertex value. std::round(float) calls the CRT under /fp:strict.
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

    // The pointer global at 0x005C5840 is process_graphics.current_viewport
    // (Graphics+0xB00). The bounds +0x11C/+0x124 are ViewportState Vector2
    // members.

    // Every clipping comparison re-reads Graphics+0xB00. The COMISS/JBE
    // comparisons accept unordered (NaN) inputs, so the tests are written as
    // !(lower > vertex) and !(vertex > upper) rather than >=/<=. An offscreen
    // quad returns before texture or color submission.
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
        // SprtDataInf::texture_id is at +8; the D3D9 texture cache is at
        // +0x06000E08. A texture change flushes queued draws first.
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
            case anm_color_mode::primary:
            case anm_color_mode::secondary: {
                main_color.word=animation->base.flags.script_bits.color_mode==anm_color_mode::primary?animation->base.color:animation->base.secondary_color;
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
            case anm_color_mode::horizontal_gradient:
            case anm_color_mode::vertical_gradient: {
                main_color.word=animation->base.color;
                other_color.word=animation->base.secondary_color;
                if (color_override!=0) {
                    ANM_MUL4_TINT_INTO(main_color,multiply_color_128_saturating);
                    ANM_MUL4_TINT_INTO(other_color,multiply_color_128_saturating);
                }
                // Modes 2 and 3 each store all four vertex colors, even though
                // two output colors coincide in both branches.
                if (animation->base.flags.script_bits.color_mode==anm_color_mode::horizontal_gradient) {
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
            case anm_color_mode::modulated: {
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
            animation->base.flags.render_bits.texture_combine_mode != anm_texture_combine_mode::modulate_color_diffuse_alpha ? std::uint8_t{0} : std::uint8_t{3});

        // U uses base UV indices 0 and 2; V uses 0 and 1. V is written in
        // vertex order 0, 2, 1, 3: the second V derives from V0 and V3 from
        // V1. Texture UV scaling uses +0x398 and +0x68/+0x6C.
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
