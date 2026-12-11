#include "StageResource.hpp"
#include "Graphics.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "NativeRendererClassificationOwner.hpp"
#include "NativeScreenEffect.hpp"

namespace th20 {
extern const float native_one;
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

// Function-chain registration uses the original late-pass cdecl bridge.
std::int32_t __cdecl stage_background_late_callback(void* owner) {
    return static_cast<StageResourceOwner*>(owner)->draw_background_late();
}

} // namespace th20
