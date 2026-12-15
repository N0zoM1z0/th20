// Whole original 2769B/683-x86 Mode6 renderer, complete native strict exact.
// Canonical 2792/2792B comparison includes genuine 3B alignment, five
// compiler-generated original case pointers and all 111 independent COFF
// relocations (28 E8, 78 body HIGHLOW, five after-RET pointer fields).
// Original 1378B setup, 25B depth, 3159B quad submit are separate exact
// callees; the enclosing 5993B Draw dispatcher remains NONEXACT.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationDepthMath.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "SpriteVertices.hpp"
#include "Vector3.hpp"
#include <cstdint>
#include <cstddef>

namespace th20 {
std::uint8_t __cdecl multiply_color_128_saturating(std::uint8_t a,std::uint8_t b);
std::uint8_t __cdecl multiply_color_normalized(std::uint8_t a,std::uint8_t b);

union Mode6PackedColor {
    std::uint32_t word;
    AnimationColorChannels lanes;
};
static_assert(sizeof(Mode6PackedColor)==4);

// Native pixel arithmetic uses four actual independent B/G/R/A channel
// calls; keep their ordinary channel order instead of byte-swizzle helpers.
#define ANM6_TINT(value) { \
    (value).lanes.red=multiply_color_128_saturating((value).lanes.red,this->draw_color.channels.red); \
    (value).lanes.green=multiply_color_128_saturating((value).lanes.green,this->draw_color.channels.green); \
    (value).lanes.blue=multiply_color_128_saturating((value).lanes.blue,this->draw_color.channels.blue); \
    (value).lanes.alpha=multiply_color_128_saturating((value).lanes.alpha,this->draw_color.channels.alpha); \
}
#define ANM6_BLEND_COLOR(value,other) { \
    (value).lanes.red=multiply_color_normalized((value).lanes.red,(other).lanes.red); \
    (value).lanes.green=multiply_color_normalized((value).lanes.green,(other).lanes.green); \
    (value).lanes.blue=multiply_color_normalized((value).lanes.blue,(other).lanes.blue); \
    (value).lanes.alpha=multiply_color_normalized((value).lanes.alpha,(other).lanes.alpha); \
}

std::int32_t SprtCtrlInf::draw_complex_mode6(SprtInf* animation) {
    if (prepare_complex_mode6(animation)) return -1;

    FVector camera_vector;
    const float fog_span=process_graphics.current_viewport->fog.near_distance-
                         process_graphics.current_viewport->fog.far_distance;
    camera_vector=animation->base.position + animation->entity_position +
                  animation->base.position_offset - process_graphics.current_viewport->position;
    if (animation->base.flags.placement_bits.viewport_placement_mode && animation->parent==nullptr) {
        camera_vector.x+=static_cast<float>(window_state.scaled_width)/2.0f;
        camera_vector.y+=(static_cast<float>(window_state.scaled_height)-constants::four_hundred_forty_eight)/2.0f;
    }
    float depth=animation_depth(camera_vector);
    Mode6PackedColor main_color, other_color;

    switch(animation->base.flags.script_bits.color_mode) {
    default: break;
    case 0:
    case 1: {
        float fade;
        main_color.word=(animation->base.flags.script_bits.color_mode==0)?animation->base.color:animation->base.secondary_color;
        if (this->color_override!=0) { ANM6_TINT(main_color); }
        if (depth > process_graphics.current_viewport->fog.near_distance) {
            fade=(process_graphics.current_viewport->fog.near_distance-depth)/fog_span;
            if (fade>=1.0f) return -1;
            // The original fog float channels are truncated to signed int
            // before computing their per-byte normalized differences.
            screen_quad_vertices[0].channels.blue=static_cast<std::uint8_t>(
                main_color.lanes.blue-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    (static_cast<float>(static_cast<std::int32_t>(main_color.lanes.blue)-
                      static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[0])))*fade)));
            screen_quad_vertices[0].channels.green=static_cast<std::uint8_t>(
                main_color.lanes.green-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    (static_cast<float>(static_cast<std::int32_t>(main_color.lanes.green)-
                      static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[1])))*fade)));
            screen_quad_vertices[0].channels.red=static_cast<std::uint8_t>(
                main_color.lanes.red-static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    (static_cast<float>(static_cast<std::int32_t>(main_color.lanes.red)-
                      static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[2])))*fade)));
            screen_quad_vertices[0].channels.alpha=static_cast<std::uint8_t>(static_cast<std::int32_t>(
                static_cast<float>(main_color.lanes.alpha)*(1.0f-fade*fade*fade)));

        } else {
            screen_quad_vertices[0].color=main_color.word;
        }
        if ((animation->base.flags.state_flags >> 20) & 1u) {
            // Compare original lower bound first: unordered values follow
            // the original JB pass path rather than an inverted JA check.
            if (animation->base.camera_fade_end >= depth) return -1;
            if (depth<animation->base.camera_fade_start) {
                fade=(animation->base.camera_fade_start-depth)/
                           (animation->base.camera_fade_start-animation->base.camera_fade_end);
                screen_quad_vertices[0].channels.alpha=static_cast<std::uint8_t>(
                    static_cast<std::int32_t>(static_cast<float>(screen_quad_vertices[0].channels.alpha)*(1.0f-fade)));
            }
        }
        screen_quad_vertices[1].color=screen_quad_vertices[0].color;
        screen_quad_vertices[2].color=screen_quad_vertices[0].color;
        screen_quad_vertices[3].color=screen_quad_vertices[0].color;
        break;
    }
    case 2:
    case 3: {
        main_color.word=animation->base.color;
        other_color.word=animation->base.secondary_color;
        if (this->color_override!=0) { ANM6_TINT(main_color); ANM6_TINT(other_color); }
        if (depth > process_graphics.current_viewport->fog.near_distance) {
            depth=(process_graphics.current_viewport->fog.near_distance-depth)/fog_span;
            if (depth>=1.0f) return -1;
            // In this original mode both endpoints interpolate independently;
            // the original fade of alpha is linear rather than cubic.
            screen_quad_vertices[0].channels.blue=static_cast<std::uint8_t>(main_color.lanes.blue-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(main_color.lanes.blue)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[0]))*depth)));
            screen_quad_vertices[0].channels.green=static_cast<std::uint8_t>(main_color.lanes.green-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(main_color.lanes.green)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[1]))*depth)));
            screen_quad_vertices[0].channels.red=static_cast<std::uint8_t>(main_color.lanes.red-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(main_color.lanes.red)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[2]))*depth)));
            screen_quad_vertices[0].channels.alpha=static_cast<std::uint8_t>(static_cast<std::int32_t>(
                static_cast<float>(main_color.lanes.alpha)*(1.0f-depth)));
            screen_quad_vertices[3].channels.blue=static_cast<std::uint8_t>(other_color.lanes.blue-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(other_color.lanes.blue)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[0]))*depth)));
            screen_quad_vertices[3].channels.green=static_cast<std::uint8_t>(other_color.lanes.green-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(other_color.lanes.green)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[1]))*depth)));
            screen_quad_vertices[3].channels.red=static_cast<std::uint8_t>(other_color.lanes.red-
                static_cast<std::uint8_t>(static_cast<std::int32_t>(
                    static_cast<float>(static_cast<std::int32_t>(other_color.lanes.red)-
                        static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[2]))*depth)));
            screen_quad_vertices[3].channels.alpha=static_cast<std::uint8_t>(static_cast<std::int32_t>(
                static_cast<float>(other_color.lanes.alpha)*(1.0f-depth)));


        } else {
            screen_quad_vertices[0].color=main_color.word;
            screen_quad_vertices[3].color=other_color.word;
        }
        if (animation->base.flags.script_bits.color_mode==2) {
            screen_quad_vertices[2].color=screen_quad_vertices[0].color;
            screen_quad_vertices[1].color=screen_quad_vertices[3].color;
        } else {
            screen_quad_vertices[1].color=screen_quad_vertices[0].color;
            screen_quad_vertices[2].color=screen_quad_vertices[3].color;
        }
        break;
    }
    case 4: {
        main_color.word=animation->base.color;
        other_color.word=animation->base.secondary_color;
        ANM6_BLEND_COLOR(main_color,other_color);
        if (this->color_override!=0) { ANM6_TINT(main_color); }
        if (depth > process_graphics.current_viewport->fog.near_distance) {
            depth=(process_graphics.current_viewport->fog.near_distance-depth)/fog_span;
            if (depth>=1.0f) return -1;
            screen_quad_vertices[0].channels.blue=static_cast<std::uint8_t>(main_color.lanes.blue-
                static_cast<std::uint8_t>(static_cast<std::int32_t>((static_cast<float>(
                    static_cast<std::int32_t>(main_color.lanes.blue)-static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[0])))*depth)));
            screen_quad_vertices[0].channels.green=static_cast<std::uint8_t>(main_color.lanes.green-
                static_cast<std::uint8_t>(static_cast<std::int32_t>((static_cast<float>(
                    static_cast<std::int32_t>(main_color.lanes.green)-static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[1])))*depth)));
            screen_quad_vertices[0].channels.red=static_cast<std::uint8_t>(main_color.lanes.red-
                static_cast<std::uint8_t>(static_cast<std::int32_t>((static_cast<float>(
                    static_cast<std::int32_t>(main_color.lanes.red)-static_cast<std::int32_t>(process_graphics.current_viewport->fog.channels[2])))*depth)));
            screen_quad_vertices[0].channels.alpha=static_cast<std::uint8_t>(static_cast<std::int32_t>(
                static_cast<float>(main_color.lanes.alpha)*(1.0f-depth*depth*depth)));

        } else {
            screen_quad_vertices[0].color=main_color.word;
        }
        screen_quad_vertices[1].color=screen_quad_vertices[0].color;
        screen_quad_vertices[2].color=screen_quad_vertices[0].color;
        screen_quad_vertices[3].color=screen_quad_vertices[0].color;
        break;
    }

    }
    return render_quad(animation,2);
}
#undef ANM6_TINT
#undef ANM6_BLEND_COLOR
} // namespace th20
