// Full 49-mode / two-stage Animation draw dispatcher reconstructed from the
// immutable 5,993-byte original at 0x00443880. SOURCE-PRESENT NONEXACT:
// original 123 E8 calls, 49+31 genuine pointer tables and 32 in-body PE
// relocation target roles are independently known. Current C++ compiles to
// a 5,985B/1,499-head body. All 123 call targets remain in original order;
// 117/123 physical E8 positions and 29/32 body HIGHLOW site/target pairs
// align, with 32B aggregate E8 displacement and 4,979/5,368 ordinary bytes.
// Modes35/36 now reproduce both dead-result m32 stores and register-register
// scale adjustments; mode45/46's two scalar reloads and 8B extent gap remain.
// This parent remains NONEXACT.
#include "Animation.hpp"
#include "AnimationCallback.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {
std::uint32_t __fastcall animation_draw_color_490(Animation*);
std::uint32_t __fastcall animation_draw_color_494(Animation*);
std::uint32_t __fastcall animation_draw_enabled(Animation*);
float __fastcall animation_inherited_aux_scale_x(Animation*);
std::int32_t __fastcall graphics_enable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
extern const float native_two;

// Keep the width-half expression in the renderer argument phase. MSVC's
// inline expansion preserves the native scale-first, width-second order.
static __forceinline std::int32_t draw_shape_43c780_with_expanded_width(
        AnimationDrawDetailedOwner* renderer, const Vector3& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_shape_43c780(position.x, position.y, scale,
        width + (height / native_two), height, angle, count, color0, color1);
}
static __forceinline std::int32_t draw_shape_43c780_with_reduced_width(
        AnimationDrawDetailedOwner* renderer, const Vector3& position,
        float scale, float width, float height, float angle, int count,
        std::uint32_t color0, std::uint32_t color1) {
    return renderer->draw_shape_43c780(position.x, position.y, scale,
        width - (height / native_two), height, angle, count, color0, color1);
}

#if defined(_M_IX86)
static_assert(offsetof(AnimationBase, color_490) == 0x490);
static_assert(offsetof(AnimationBase, color_494) == 0x494);
static_assert(offsetof(AnimationBase, flags) == 0x498);
static_assert(offsetof(Animation, callback) == 0x568);
static_assert(offsetof(Animation, retirement_state) == 0x570);
static_assert(offsetof(WindowState, scale) == 0x20C0);
#endif


std::int32_t AnimationPoolOwner::draw(Animation* animation) {
    // Original ECX this is the existing game AnimationPoolOwner. The
    // same-layout local view provides names for currently unsourced private
    // renderer methods; no duplicate vtable or object storage is produced.
    if ((animation->base.flags.word_04 & 1u) == 0) return -1;
    if (animation->callback) animation->callback->draw();
    if (!animation_draw_enabled(animation)) return -1;
    if (animation->retirement_state != 0) return -1;
    graphics_disable_depth_writes(&process_graphics);

    // Main original 49-entry switch at 0x0044391F. Cases 24,25 and 47/48
    // never reach the original 31-entry nested switch despite their IDs.
    switch (animation->base.flags.bytes_00.animation_mode) {
    case 0:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode0(animation);
    case 1:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode1(animation);
    case 4:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode4(animation);
    case 5:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode5(animation);
    case 6:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_complex_mode6(animation);
    case 7:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_simple_mode7(animation);
    case 8:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_simple_mode8(animation);
    case 15:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        graphics_enable_fog(&process_graphics);
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_simple_mode8(animation);
        graphics_disable_fog(&process_graphics);
        return 0;
    case 9:
    case 12:
    case 13:
    case 14:
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_strip_mode9(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 11:
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_strip_mode11(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 24:
    case 25:
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_mesh_2425(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 47:
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_mesh_2425(animation, animation->geometry, (animation->base.variables.draw_shape_count * 2));
    case 48:
        graphics_enable_fog(&process_graphics);
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_mesh_2425(animation, animation->geometry, 3);
        graphics_disable_fog(&process_graphics);
        return 0;
    case 2:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode2(animation);
    case 3:
        if (animation->base.channels_490.alpha == 0 &&
            animation->base.channels_494.alpha == 0) return -1;
        return reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_quad_mode1(animation);
    // Original primary switch has 49 DIRECT case pointers. Only the
    // explicitly named 28 cases below enter the true 31-pointer nested
    // switch; 24/25 and 47/48 are independent mesh routes.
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
    // Native 0x00443C1D enters the nested switch for only 16..22 and
    // 26..46; the physical second jump-table indexes mode -16. Keep the
    // complete nested dispatcher in this same main-switch case block:
    // moving it outside inserts non-native return branches before it.
    Vector3 position;
    float angle = animation->rotation_z_value();
    float width = animation->width();
    float height = animation->height();
    animation->position(position);
    if (animation->parent_55c &&
        ((animation->base.flags.word_04 >> 12) & 1u) == 0) {
        angle += animation->parent_55c->rotation_z_value();
    }
    reinterpret_cast<AnimationQuadSubmitOwner*>(this)->bind_native_texture_state(animation);
    if (animation->base.flags.scale_mode == 1 || animation->base.flags.scale_mode == 5) {
        width *= window_state.scale;
        height *= window_state.scale;
    } else if (animation->base.flags.scale_mode == 2 || animation->base.flags.scale_mode == 6) {
        width *= window_state.scale * 0.5f;
        height *= window_state.scale * 0.5f;
    }


    switch (animation->base.flags.bytes_00.animation_mode) {
    float first_inherited_scale;
    case 26: {
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43cd40((position.x),(position.y),width,angle,animation_draw_color_490(animation),(animation->base.flags.bits_09.color_mode ? animation_draw_color_494(animation) : animation_draw_color_490(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case 16:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_rect_439a00((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),animation_draw_color_490(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 27: {
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43b0e0((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),(animation->base.flags.bits_09.color_mode ? animation_draw_color_494(animation) : animation_draw_color_490(animation)),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    }
    case 20:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_rect_439a00((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),animation_draw_color_494(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 21:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43a1c0((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),animation_draw_color_490(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 22:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43a1c0((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),animation_draw_color_494(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 37:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43a2b0((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 38:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43a750((position.x),(position.y),width,height,(animation->base.variables.rounded_shape_radius),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation));
        break;
    case 39:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43ab20((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*native_two,height-(animation->base.variables.ring_center_radius)*native_two,
                                     (animation->base.variables.ring_center_radius),(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 40:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43ab20((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*native_two,height-(animation->base.variables.ring_center_radius)*native_two,
                                     (animation->base.variables.ring_center_radius) + (animation->base.variables.ring_thickness) / native_two,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 41:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43ab20((position.x),(position.y),width-(animation->base.variables.ring_center_radius)*native_two,height-(animation->base.variables.ring_center_radius)*native_two,
                                     (animation->base.variables.ring_center_radius) - (animation->base.variables.ring_thickness) / native_two,(animation->base.variables.ring_thickness),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 28:
        // horizontal_anchor/vertical_anchor are the horizontal/vertical 0..2 anchor indices.
        // The native caller pushes vertical (+0x4AC) before horizontal (+0x4A8)
        // for this cdecl child, whose last two source parameters are named.
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43e2c0((position.x),(position.y),width,height,angle,animation_draw_color_490(animation),animation_draw_color_494(animation),(animation->base.flags.horizontal_anchor),(animation->base.flags.vertical_anchor));
        break;
    case 17:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43b960((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 31:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43c180((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 33:
        // Original passes BOTH native packed colors; the alternate-color
        // getter is a real eighth parameter, not an unused extra call.
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43c4e0((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 34:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43c780((position.x),(position.y),animation_inherited_aux_scale_x(animation),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 35: {
        first_inherited_scale=animation_inherited_aux_scale_x(animation);
        const auto second_color=animation_draw_color_494(animation);
        const auto first_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_shape_43c780_with_expanded_width(
            reinterpret_cast<AnimationDrawDetailedOwner*>(this),position,
            animation_inherited_aux_scale_x(animation)+(height/native_two),
            width,height,angle,quad_count,first_color,second_color);
        break;
    }
    case 36: {
        first_inherited_scale=animation_inherited_aux_scale_x(animation);
        const auto second_color=animation_draw_color_494(animation);
        const auto first_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        draw_shape_43c780_with_reduced_width(
            reinterpret_cast<AnimationDrawDetailedOwner*>(this),position,
            animation_inherited_aux_scale_x(animation)-(height/native_two),
            width,height,angle,quad_count,first_color,second_color);
        break;
    }
    case 18:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43bc60((position.x),(position.y),width,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation));
        break;
    case 19:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43be80((position.x),(position.y),width,height,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 29: {
        // Original getters run before the size expression. These are the
        // actual passed colors/count, not codegen-only temporary values.
        const auto second_color=animation_draw_color_494(animation);
        const auto first_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43be80(
            position.x,position.y,width + (height/native_two),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case 30: {
        const auto second_color=animation_draw_color_494(animation);
        const auto first_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43be80(
            position.x,position.y,width - (height/native_two),height,angle,
            quad_count,first_color,second_color);
        break;
    }
    case 32:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43d830((position.x),(position.y),animation_draw_color_490(animation));
        break;
    case 42:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43d9b0((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 43:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43dce0((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation));
        break;
    case 44:
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43df30((position.x),(position.y),width,animation_inherited_aux_scale_x(animation),height,angle,(animation->base.variables.draw_shape_count),animation_draw_color_490(animation),animation_draw_color_494(animation));
        break;
    case 45: {
        // Native evaluates the scale half before the getter and recomputes
        // the width half afterwards, while preparing the renderer arguments.
        const auto secondary_color=animation_draw_color_494(animation);
        const auto primary_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        const float half_for_scale=height/native_two;
        const float adjusted_scale=animation_inherited_aux_scale_x(animation)+half_for_scale;
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43df30(
            position.x,position.y,width+(height/native_two),adjusted_scale,height,
            angle,quad_count,primary_color,secondary_color);
        break;
    }
    case 46: {
        // Keep the same phase order as mode45, with native subtraction
        // operand order for adjusted scale and the later width argument.
        const auto secondary_color=animation_draw_color_494(animation);
        const auto primary_color=animation_draw_color_490(animation);
        const auto quad_count=animation->base.variables.draw_shape_count;
        const float half_for_scale=height/native_two;
        const float inherited_scale=animation_inherited_aux_scale_x(animation);
        const float adjusted_scale=inherited_scale-half_for_scale;
        reinterpret_cast<AnimationDrawDetailedOwner*>(this)->draw_shape_43df30(
            position.x,position.y,width-(height/native_two),adjusted_scale,height,
            angle,quad_count,primary_color,secondary_color);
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
