#include "StageResource.hpp"
#include "Graphics.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "NativeRendererClassificationOwner.hpp"
#include "NativeRendererTintOwner.hpp"
#include "NativeScreenEffect.hpp"

namespace th20 {
std::int32_t __fastcall graphics_enable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_fog(Graphics*);
std::int32_t __fastcall graphics_enable_depth_writes(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

std::int32_t StageResourceOwner::draw_background_late() {
    if ((state_flags >> 3) & 1u)
        return 1;

    if (!((state_flags >> 2) & 1u) || static_cast<std::int32_t>(fade_timer) < 60) {
        current_animation_pool->flush_draws();
        // Preserve the two viewport point lanes as their actual raw scalar bits.
        *reinterpret_cast<std::uint32_t*>(&script_state.camera.points[0].x) =
            *reinterpret_cast<const std::uint32_t*>(&process_graphics.viewports[3].points[2].x);
        *reinterpret_cast<std::uint32_t*>(&script_state.camera.points[0].y) =
            *reinterpret_cast<const std::uint32_t*>(&process_graphics.viewports[3].points[2].y);
        process_graphics.viewports[3] = script_state.camera;
        process_graphics.select_view_477520(3);
        graphics_disable_fog(&process_graphics);
        graphics_disable_depth_writes(&process_graphics);
        process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        static_cast<NativeRendererClassificationOwner*>(current_animation_pool)->select_renderer_group_449e40(0x27);
        process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        static_cast<NativeRendererClassificationOwner*>(current_animation_pool)->select_renderer_group_449e40(0x28);
        process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        process_graphics.set_render_state_4d9db0(D3DRS_FOGCOLOR, script_state.camera.fog.packed);
        process_graphics.set_render_state_4d9db0(D3DRS_FOGSTART,
            *reinterpret_cast<const std::uint32_t*>(&script_state.camera.fog.near_distance));
        process_graphics.set_render_state_4d9db0(D3DRS_FOGEND,
            *reinterpret_cast<const std::uint32_t*>(&script_state.camera.fog.far_distance));
    }

    if ((state_flags >> 2) & 1u) {
        if (static_cast<std::int32_t>(fade_timer) < 30) {
            // Preserve the overlay during the first half of the fade.
        } else {
            script_state.overlay_channels.alpha = 0;
        }
    }

    if (state_flags & 1u) {
        graphics_disable_depth_writes(&process_graphics);
        graphics_enable_fog(&process_graphics);
        draw_objects_for_layer(8);
        draw_objects_for_layer(9);
        draw_objects_for_layer(10);
        draw_objects_for_layer(11);
        current_animation_pool->flush_draws();
    }
    current_animation_pool->reset_draw_cache_475120();
    if (static_cast<std::int32_t>(fade_timer) > 0) {
        fade_timer--;
        if (fade_timer.at_most(0)) {
            script_state.overlay_channels.alpha = 0xff;
            if ((state_flags >> 1) & 1u)
                state_flags |= 8u;
            script_state.overlay_color = 0x00ffffffu;
            state_flags &= ~2u;
            state_flags &= ~4u;
        }
    }
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    graphics_disable_fog(&process_graphics);
    return 1;
}

// The original tint operation enables the same packed color consumed by
// the quad and mesh drawing paths. reset_draw_cache clears this state.
void NativeRendererTintOwner::set_draw_tint(std::uint32_t color) {
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x7D40E90) = 1;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x7D40E8C) = color;
}

std::int32_t StageResourceOwner::draw_background_early() {
    if ((state_flags >> 3) & 1u)
        return 1;

    if (!((state_flags >> 2) & 1u) || static_cast<std::int32_t>(fade_timer) < 60) {
        current_animation_pool->flush_draws();
        *reinterpret_cast<std::uint32_t*>(&script_state.camera.points[0].x) =
            *reinterpret_cast<const std::uint32_t*>(&process_graphics.viewports[3].points[2].x);
        *reinterpret_cast<std::uint32_t*>(&script_state.camera.points[0].y) =
            *reinterpret_cast<const std::uint32_t*>(&process_graphics.viewports[3].points[2].y);
        process_graphics.viewports[3] = script_state.camera;
        process_graphics.select_view_477520(3);
        graphics_enable_depth_writes(&process_graphics);
        process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        process_graphics.set_render_state_4d9db0(D3DRS_FOGCOLOR, script_state.camera.fog.packed);
        process_graphics.set_render_state_4d9db0(D3DRS_FOGSTART,
            *reinterpret_cast<const std::uint32_t*>(&script_state.camera.fog.near_distance));
        process_graphics.set_render_state_4d9db0(D3DRS_FOGEND,
            *reinterpret_cast<const std::uint32_t*>(&script_state.camera.fog.far_distance));
        D3DRECT fog_rectangle, black_rectangle;
        if (!((state_flags >> 2) & 1u) || static_cast<std::int32_t>(frame_count) >= 34) {
            fog_rectangle.x1 = process_graphics.viewports[3].viewport.x;
            fog_rectangle.y1 = process_graphics.viewports[3].viewport.y;
            fog_rectangle.x2 = process_graphics.viewports[3].viewport.x + process_graphics.viewports[3].viewport.width;
            fog_rectangle.y2 = process_graphics.viewports[3].viewport.y + process_graphics.viewports[3].viewport.height;
            process_graphics.get_device()->Clear(1, &fog_rectangle, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                script_state.camera.fog.packed, 1.0f, 0);
        } else {
            black_rectangle.x1 = process_graphics.viewports[3].viewport.x;
            black_rectangle.y1 = process_graphics.viewports[3].viewport.y;
            black_rectangle.x2 = process_graphics.viewports[3].viewport.x + process_graphics.viewports[3].viewport.width;
            black_rectangle.y2 = process_graphics.viewports[3].viewport.y + process_graphics.viewports[3].viewport.height;
            process_graphics.get_device()->Clear(1, &black_rectangle, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                0xff000000, 1.0f, 0);
        }
    }

    if ((state_flags >> 2) & 1u) {
        if (static_cast<std::int32_t>(fade_timer) < 30) {
            screen_effect_priority(3, 30, 0, 0, 0, 10);
            state_flags |= 1u;
            fade_timer = 1;
        } else {
            script_state.overlay_channels.alpha = 0;
            state_flags &= ~1u;
        }
    }
    if (script_state.overlay_channels.alpha != 0) {
        static_cast<NativeRendererTintOwner*>(current_animation_pool)->set_draw_tint(script_state.overlay_color);
        script_state.overlay_channels.alpha = 0;
    }
    render_counts.visible_objects = 0;
    render_counts.culled_objects = 0;
    render_counts.primitive_draws = 0;
    if (state_flags & 1u) {
        graphics_enable_fog(&process_graphics);
        draw_objects_for_layer(0);
        draw_objects_for_layer(1);
        draw_objects_for_layer(2);
        draw_objects_for_layer(3);
        draw_objects_for_layer(4);
        draw_objects_for_layer(5);
        draw_objects_for_layer(6);
        draw_objects_for_layer(7);
        current_animation_pool->flush_draws();
    }
    current_animation_pool->reset_draw_cache_475120();
    graphics_disable_depth_writes(&process_graphics);
    process_graphics.set_render_state_4d9db0(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    return 1;
}

std::int32_t __cdecl stage_background_early_callback(void* owner) {
    return static_cast<StageResourceOwner*>(owner)->draw_background_early();
}

// Function-chain registration uses the original late-pass cdecl bridge.
std::int32_t __cdecl stage_background_late_callback(void* owner) {
    return static_cast<StageResourceOwner*>(owner)->draw_background_late();
}

} // namespace th20
