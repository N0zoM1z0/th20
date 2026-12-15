// SprtInf draw dispatcher (0x00443880): a 49-mode primary switch with a
// nested switch for the primitive shape modes. Modes 35/36/45/46 re-read
// their scalar fields at each use.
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
    if ((animation->base.flags.state_flags & 1u) == 0) return -1;
    if (animation->callback) animation->callback->draw();
    if (!animation_draw_enabled(animation)) return -1;
    if (animation->retirement_state != 0) return -1;
    graphics_disable_depth_writes(&process_graphics);

    // Main 49-entry switch (0x0044391F). Cases 24/25 and 47/48 never reach
    // the 31-entry nested switch despite their IDs.
    switch (animation->base.flags.modes.animation_mode) {
    case 0:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode0(animation);
    case 1:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode1(animation);
    case 4:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode4(animation);
    case 5:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode5(animation);
    case 6:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_complex_mode6(animation);
    case 7:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_simple_mode7(animation);
    case 8:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_simple_mode8(animation);
    case 15:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        graphics_enable_fog(&process_graphics);
        this->draw_simple_mode8(animation);
        graphics_disable_fog(&process_graphics);
        return 0;
    case 9:
    case 12:
    case 13:
    case 14:
        return this->draw_strip_mode9(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 11:
        return this->draw_strip_mode11(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 24:
    case 25:
        return this->draw_world_strip(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 47:
        return this->draw_world_strip(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 48:
        graphics_enable_fog(&process_graphics);
        this->draw_world_strip(animation, animation->geometry, 3);
        graphics_disable_fog(&process_graphics);
        return 0;
    case 2:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode2(animation);
    case 3:
        if (animation->base.color_channels.alpha == 0 &&
            animation->base.secondary_color_channels.alpha == 0) return -1;
        return this->draw_quad_mode1(animation);
    // Only the 28 cases listed below enter the 31-entry nested switch;
    // 24/25 and 47/48 are separate mesh routes.
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46: {
    // The nested switch handles modes 16..22 and 26..46; its jump table is
    // indexed by mode - 16. It stays inside this case block because moving
    // it out adds extra return branches.
    FVector position;
    float angle = animation->rotation_z_value();
    float width = animation->width();
    float height = animation->height();
    animation->position(position);
    if (animation->parent &&
        ((animation->base.flags.state_flags >> 12) & 1u) == 0) {
        angle += animation->parent->rotation_z_value();
    }
    this->bind_native_texture_state(animation);
    if (animation->base.flags.scale_mode == 1 || animation->base.flags.scale_mode == 5) {
        width *= window_state.scale;
        height *= window_state.scale;
    } else if (animation->base.flags.scale_mode == 2 || animation->base.flags.scale_mode == 6) {
        width *= window_state.scale * 0.5f;
        height *= window_state.scale * 0.5f;
    }


    switch (animation->base.flags.modes.animation_mode) {
    float first_inherited_scale;
    case 26: {
        this->draw_two_point_line((position.x),(position.y),width,angle,animation_draw_color(animation),(animation->base.flags.script_bits.color_mode ? animation_draw_secondary_color(animation) : animation_draw_color(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case 16:
        this->draw_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 27: {
        this->draw_closed_line_strip((position.x),(position.y),width,height,angle,animation_draw_color(animation),(animation->base.flags.script_bits.color_mode ? animation_draw_secondary_color(animation) : animation_draw_color(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case 20:
        this->draw_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 21:
        this->draw_outlined_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 22:
        this->draw_outlined_rect((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 37:
        this->draw_rounded_fan((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 38:
        this->draw_rounded_line((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case 39:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius),(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 40:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius) + (animation->base.variables.ring_thickness) / 2.0f,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 41:
        this->draw_ring((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*2.0f,height-(animation->base.variables.ring_center_radius)*2.0f,
                                     (animation->base.variables.ring_center_radius) - (animation->base.variables.ring_thickness) / 2.0f,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 28:
        // horizontal_anchor/vertical_anchor are the 0..2 anchor indices,
        // passed as the last two cdecl arguments (vertical +0x4AC is pushed
        // before horizontal +0x4A8).
        this->draw_triangle((position.x),(position.y),width,height,angle,animation_draw_color(animation),animation_draw_secondary_color(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 17:
        this->draw_simple_fan((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 31:
        this->draw_elliptic_fan((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 33:
        // Both packed colors are passed; the secondary color is the eighth
        // argument.
        this->draw_elliptic_line((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 34:
        this->draw_rotated_ring((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 35: {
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
    case 36: {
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
    case 18:
        this->draw_simple_line((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case 19:
        this->draw_polar_strip((position.x),(position.y),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 29: {
        // The color and count getters run before the size expression.
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        this->draw_polar_strip(
            position.x,position.y,width + (height/2.0f),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case 30: {
        const auto second_color=animation_draw_secondary_color(animation);
        const auto first_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        this->draw_polar_strip(
            position.x,position.y,width - (height/2.0f),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case 32:
        this->draw_point((position.x),(position.y),animation_draw_color(animation));
        break;
    case 42:
        this->draw_alternate_fan((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 43:
        this->draw_alternate_line((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation));
        break;
    case 44:
        this->draw_alternate_strip((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),height,angle,(animation->base.variables.draw_shape_count),animation_draw_color(animation),animation_draw_secondary_color(animation));
        break;
    case 45: {
        const auto secondary_color=animation_draw_secondary_color(animation);
        const auto primary_color=animation_draw_color(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_alternate_strip_with_expanded_width(
            this,position,
            animation_inherited_aux_scale_x(animation)+(height/2.0f),
            width,height,angle,quad_count,primary_color,secondary_color);
        break;
    }
    case 46: {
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
    case 10:
    case 23:
    default:
        return 0;
    }
}
} // namespace th20
