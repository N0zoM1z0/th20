// SprtInf draw dispatcher (0x00443880): a 49-mode primary switch with a
// nested switch for the primitive shape modes. Modes 35/36/45/46 re-read
// their scalar fields at each use.
#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "AnimationCallback.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_color(SprtInf*);
std::uint32_t __fastcall animation_draw_secondary_color(SprtInf*);
std::uint32_t __fastcall animation_draw_enabled(SprtInf*);
float __fastcall animation_inherited_aux_scale_x(SprtInf*);
std::int32_t __fastcall graphics_enable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

// The half-width is computed while the renderer arguments are evaluated;
// the forced inline keeps the scale-first, width-second order.
static __forceinline std::int32_t draw_rotated_ring_with_expanded_width(
        SprtCtrlInf* renderer, const FVector& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_rotated_ring(position.x, position.y, scale,
        width + (height / 2.0f), height, angle, count, color0, color1);
}
static __forceinline std::int32_t draw_rotated_ring_with_reduced_width(
        SprtCtrlInf* renderer, const FVector& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_rotated_ring(position.x, position.y, scale,
        width - (height / 2.0f), height, angle, count, color0, color1);
}
static __forceinline std::int32_t draw_alternate_strip_with_expanded_width(
        SprtCtrlInf* renderer, const FVector& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_alternate_strip(position.x, position.y,
        width + (height / 2.0f), scale, height, angle, count, color0, color1);
}
static __forceinline std::int32_t draw_alternate_strip_with_reduced_width(
        SprtCtrlInf* renderer, const FVector& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_alternate_strip(position.x, position.y,
        width - (height / 2.0f), scale, height, angle, count, color0, color1);
}

#if defined(_M_IX86)
static_assert(offsetof(AnimationBase, color) == 0x490);
static_assert(offsetof(AnimationBase, secondary_color) == 0x494);
static_assert(offsetof(AnimationBase, flags) == 0x498);
static_assert(offsetof(SprtInf, callback) == 0x568);
static_assert(offsetof(SprtInf, retirement_state) == 0x570);
static_assert(offsetof(WindowState, scale) == 0x20C0);
#endif


std::int32_t SprtCtrlInf::draw(SprtInf* animation) {
    if ((animation->base.flags.state_flags & anm_state_flag::drawing_enabled) == 0) return -1;
    if (animation->callback) animation->callback->draw();
    if (!animation_draw_enabled(animation)) return -1;
    if (animation->retirement_state != anm_retirement_state::alive) return -1;
    graphics_disable_depth_writes(&process_graphics);

    // Main 49-entry switch (0x0044391F). Cases 24/25 and 47/48 never reach
    // the 31-entry nested switch despite their IDs.
    switch (animation->base.flags.modes.animation_mode) {
    case anm_draw_mode::quad:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_snapped_quad(animation);
    case anm_draw_mode::quad_rotated:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_rotated_quad(animation);
    case anm_draw_mode::billboard:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_billboard(animation);
    case anm_draw_mode::rotated_3d_quad:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_rotated_3d_quad(animation);
    case anm_draw_mode::billboard_fog:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_billboard_fog(animation);
    case anm_draw_mode::rotated_3d_quad_fog:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_rotated_3d_quad_fog(animation);
    case anm_draw_mode::world_matrix_quad:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_world_matrix_quad(animation);
    case anm_draw_mode::world_matrix_quad_fog:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        graphics_enable_fog(&process_graphics);
        this->draw_world_matrix_quad(animation);
        graphics_disable_fog(&process_graphics);
        return 0;
    case anm_draw_mode::textured_circle:
    case anm_draw_mode::textured_strip_mesh:
    case anm_draw_mode::textured_arc_even:
    case anm_draw_mode::textured_arc:
        return this->draw_screen_strip(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case anm_draw_mode::textured_fan:
        return this->draw_screen_fan(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case anm_draw_mode::textured_cylinder:
    case anm_draw_mode::textured_ring_3d:
        return this->draw_world_strip(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case anm_draw_mode::textured_ring_mesh:
        return this->draw_world_strip(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case anm_draw_mode::textured_triangle_3d_fog:
        graphics_enable_fog(&process_graphics);
        this->draw_world_strip(animation, animation->geometry, 3);
        graphics_disable_fog(&process_graphics);
        return 0;
    case anm_draw_mode::quad_unsnapped:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_unsnapped_quad(animation);
    case anm_draw_mode::quad_rotated_alt:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_rotated_quad(animation);
    // Only the 28 cases listed below enter the 31-entry nested switch;
    // 24/25 and 47/48 are separate mesh routes.
    case anm_draw_mode::rect:
    case anm_draw_mode::polygon:
    case anm_draw_mode::polygon_outline:
    case anm_draw_mode::ring:
    case anm_draw_mode::rect_gradient:
    case anm_draw_mode::rect_outline:
    case anm_draw_mode::rect_outline_gradient:
    case anm_draw_mode::line:
    case anm_draw_mode::rect_closed_strip:
    case anm_draw_mode::triangle:
    case anm_draw_mode::ring_outer:
    case anm_draw_mode::ring_inner:
    case anm_draw_mode::ellipse_fan:
    case anm_draw_mode::point:
    case anm_draw_mode::ellipse_outline:
    case anm_draw_mode::rotated_ring:
    case anm_draw_mode::rotated_ring_outer:
    case anm_draw_mode::rotated_ring_inner:
    case anm_draw_mode::rounded_fan:
    case anm_draw_mode::rounded_outline:
    case anm_draw_mode::rounded_ring:
    case anm_draw_mode::rounded_ring_outer:
    case anm_draw_mode::rounded_ring_inner:
    case anm_draw_mode::alternating_fan:
    case anm_draw_mode::alternating_outline:
    case anm_draw_mode::alternating_strip:
    case anm_draw_mode::alternating_strip_outer:
    case anm_draw_mode::alternating_strip_inner: {
    // The nested switch handles modes 16..22 and 26..46; its jump table is
    // indexed by mode - 16. It stays inside this case block because moving
    // it out adds extra return branches.
    FVector position;
    float angle = animation->rotation_z_value();
    float width = animation->width();
    float height = animation->height();
    animation->position(position);
    if (animation->parent &&
        ((animation->base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u) == 0) {
        angle += animation->parent->rotation_z_value();
    }
    this->bind_native_texture_state(animation);
    if (animation->base.flags.scale_mode == anm_scale_mode::window || animation->base.flags.scale_mode == anm_scale_mode::size_window) {
        width *= window_state.scale;
        height *= window_state.scale;
    } else if (animation->base.flags.scale_mode == anm_scale_mode::half_window || animation->base.flags.scale_mode == anm_scale_mode::size_half_window) {
        width *= window_state.scale * 0.5f;
        height *= window_state.scale * 0.5f;
    }


    switch (animation->base.flags.modes.animation_mode) {
    float first_inherited_scale;
    case anm_draw_mode::line: {
        this->draw_two_point_line((position.x),(position.y),width,angle,animation_draw_color(animation),(animation->base.flags.script_bits.color_mode ? animation_draw_secondary_color(animation) : animation_draw_color(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case anm_draw_mode::rect:
        this->draw_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case anm_draw_mode::rect_closed_strip: {
        this->draw_closed_line_strip((position.x),(position.y),width,height,angle,animation_draw_color(animation),(animation->base.flags.script_bits.color_mode ? animation_draw_secondary_color(animation) : animation_draw_color(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case anm_draw_mode::rect_gradient:
        this->draw_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case anm_draw_mode::rect_outline:
        this->draw_outlined_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case anm_draw_mode::rect_outline_gradient:
        this->draw_outlined_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case anm_draw_mode::rounded_fan:
        this->draw_rounded_fan((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::rounded_outline:
        this->draw_rounded_line((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case anm_draw_mode::rounded_ring:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius),(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::rounded_ring_outer:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius) + (animation->base.variables.ring_thickness) / 2.0f,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::rounded_ring_inner:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius) - (animation->base.variables.ring_thickness) / 2.0f,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::triangle:
        // horizontal_anchor/vertical_anchor are the 0..2 anchor indices,
        // passed as the last two cdecl arguments (vertical_anchor is pushed
        // before horizontal_anchor).
        this->draw_triangle((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case anm_draw_mode::polygon:
        this->draw_simple_fan((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::ellipse_fan:
        this->draw_elliptic_fan((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::ellipse_outline:
        // Both packed colors are passed; the secondary color is the eighth
        // argument.
        this->draw_elliptic_line((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::rotated_ring:
        this->draw_rotated_ring((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::rotated_ring_outer: {
        first_inherited_scale=animation_inherited_aux_scale_x(animation);
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_rotated_ring_with_expanded_width(
            this,position,
            animation_inherited_aux_scale_x(animation)+(height/2.0f),
            width,height,angle,quad_count,first_color,second_color);
        break;
    }
    case anm_draw_mode::rotated_ring_inner: {
        first_inherited_scale=animation_inherited_aux_scale_x(animation);
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_rotated_ring_with_reduced_width(
            this,position,
            animation_inherited_aux_scale_x(animation)-(height/2.0f),
            width,height,angle,quad_count,first_color,second_color);
        break;
    }
    case anm_draw_mode::polygon_outline:
        this->draw_simple_line((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case anm_draw_mode::ring:
        this->draw_polar_strip((position.x),(position.y),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::ring_outer: {
        // The color and count getters run before the size expression.
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        this->draw_polar_strip(
            position.x,position.y,width + (height/2.0f),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case anm_draw_mode::ring_inner: {
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        this->draw_polar_strip(
            position.x,position.y,width - (height/2.0f),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case anm_draw_mode::point:
        this->draw_point((position.x),(position.y),animation_draw_color(animation));
        break;
    case anm_draw_mode::alternating_fan:
        this->draw_alternate_fan((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::alternating_outline:
        this->draw_alternate_line((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case anm_draw_mode::alternating_strip:
        this->draw_alternate_strip((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case anm_draw_mode::alternating_strip_outer: {
        const auto secondary_color=animation_draw_secondary_color(animation);
        const auto primary_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_alternate_strip_with_expanded_width(
            this,position,
            animation_inherited_aux_scale_x(animation)+(height/2.0f),
            width,height,angle,quad_count,primary_color,secondary_color);
        break;
    }
    case anm_draw_mode::alternating_strip_inner: {
        const auto secondary_color=animation_draw_secondary_color(animation);
        const auto primary_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_alternate_strip_with_reduced_width(
            this,position,
            animation_inherited_aux_scale_x(animation)-(height/2.0f),
            width,height,angle,quad_count,primary_color,secondary_color);
        break;
    }
    default:
        break;
    }
    }
    // Nested primitives share the outer switch's zero-result path.
    [[fallthrough]];
    case anm_draw_mode::no_draw:
    case anm_draw_mode::no_draw_alt:
    default:
        return 0;
    }
}
} // namespace th20
