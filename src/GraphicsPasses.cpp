#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FPSInf.hpp"
#include "GraphicsPasses.hpp"

#include <Windows.h>
#include <timeapi.h>

#include <cstdio>

#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "ArchiveOwner.hpp"
#include "ClockScalar.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "EclRuntime.hpp"
#include "GameRandom.hpp"
#include "GameResourceIo.hpp"
#include "Graphics.hpp"
#include "SpriteVertices.hpp"
#include "Vector3.hpp"
#include "WindowState.hpp"

namespace th20 {

extern GameRandom progress_random;
extern GameRandom half_seed_random;
extern GameRandom third_seed_random;
extern template SprtInf* DiagnosticAllocator::allocate_object<SprtInf>(const char*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics* graphics);


std::uint32_t __fastcall animation_draw_enabled(SprtInf* animation);

// Startup factories in other subsystems; their results are owned elsewhere.
class InputInf;
InputInf* create_input();

// Centres the scaled frame inside the window viewport.
void Graphics::apply_render_offset() {
    float x = static_cast<float>(window_state.viewport_width - window_state.scaled_width) / 2.0f;
    float y = static_cast<float>(window_state.viewport_height - window_state.scaled_height) / 2.0f;
    ecl_diagnostic_hint("RenderOffet %f, %f\n", x, y);
    process_graphics.set_view_offset(static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
}

void SprtCtrlInf::reset_layer_marker() {
    filter_mode_cache = 0xff;
}

// Clears the offscreen target (when present) and the back buffer, then
// resets the per-frame AnimationPool render state.
std::int32_t __cdecl graphics_begin_frame(void* graphics) {
    if (process_graphics.scene_target != nullptr) {
        process_graphics.get_device()->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                                             0xFFFFFFFF, 1.0f, 0);
        if (process_graphics.get_device()->SetRenderTarget(
                0, static_cast<IDirect3DSurface9*>(process_graphics.scene_target)) != D3D_OK) {
            ecl_diagnostic_hint("error SetRenderTarget\n");
        }
        process_graphics.get_device()->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                                             process_graphics.clear_color, 1.0f, 0);
    } else {
        process_graphics.get_device()->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                                             process_graphics.clear_color, 1.0f, 0);
    }
    current_animation_pool->reset_sprite_cache();
    current_animation_pool->invalidate_texture_cache();
    current_animation_pool->invalidate_state_cache();
    current_animation_pool->invalidate_blend_mode_cache();
    current_animation_pool->reset_color_cache();
    current_animation_pool->invalidate_draw_mode();
    current_animation_pool->reset_draw_cache();
    current_animation_pool->reset_layer_marker();
    current_animation_pool->invalidate_draw_owner();
    current_animation_pool->viewport_origin_y = 0.0f;
    current_animation_pool->viewport_origin_x = 0.0f;
    current_animation_pool->invalidate_vertex_stream_cache();
    static_cast<Graphics*>(graphics)->set_clip(2);
    return chain_action::continue_chain;
}

// Clears depth inside the 416x480 frame of viewport 3 on the offscreen target.
std::int32_t __cdecl graphics_clear_scene_depth(void*) {
    if (process_graphics.scene_target != nullptr) {
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderTarget(
            0, static_cast<IDirect3DSurface9*>(process_graphics.scene_target));
        D3DRECT rect;
        rect.x1 = process_graphics.viewports[3].viewport.x;
        rect.y1 = process_graphics.viewports[3].viewport.y;
        rect.x2 = process_graphics.viewports[3].viewport.x + process_graphics.viewports[3].viewport.width;
        rect.y2 = process_graphics.viewports[3].viewport.y + process_graphics.viewports[3].viewport.height;
        process_graphics.get_device()->Clear(1, &rect, D3DCLEAR_ZBUFFER, process_graphics.clear_color,
                                             1.0f, 0);
    }
    return chain_action::continue_chain;
}

// Same as above for the second offscreen target and the playfield viewport.
std::int32_t __cdecl graphics_clear_overlay_depth(void*) {
    if (process_graphics.scene_target != nullptr) {
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderTarget(
            0, static_cast<IDirect3DSurface9*>(process_graphics.overlay_target));
        D3DRECT rect;
        rect.x1 = process_graphics.viewports[1].viewport.x;
        rect.y1 = process_graphics.viewports[1].viewport.y;
        rect.x2 = process_graphics.viewports[1].viewport.x + process_graphics.viewports[1].viewport.width;
        rect.y2 = process_graphics.viewports[1].viewport.y + process_graphics.viewports[1].viewport.height;
        process_graphics.get_device()->Clear(1, &rect, D3DCLEAR_ZBUFFER, process_graphics.clear_color,
                                             1.0f, 0);
    }
    return chain_action::continue_chain;
}

std::int32_t __cdecl graphics_select_backbuffer(void*) {
    current_animation_pool->flush_draws();
    process_graphics.get_device()->SetRenderTarget(
        0, static_cast<IDirect3DSurface9*>(process_graphics.back_buffer));
    process_graphics.get_device()->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF000000,
                                         1.0f, 0);
    return chain_action::continue_chain;
}

std::int32_t __cdecl graphics_clear_view_points(void*) {
    current_animation_pool->flush_draws();
    for (std::int32_t i = 0; i < 3; i++) {
        process_graphics.viewports[3].points[i].x = 0.0f;
        process_graphics.viewports[3].points[i].y = 0.0f;
        process_graphics.viewports[2].points[i].x = 0.0f;
        process_graphics.viewports[2].points[i].y = 0.0f;
        process_graphics.viewports[0].points[i].x = 0.0f;
        process_graphics.viewports[0].points[i].y = 0.0f;
        process_graphics.viewports[1].points[i].x = 0.0f;
        process_graphics.viewports[1].points[i].y = 0.0f;
    }
    return chain_action::continue_chain;
}

// Chain start-up for the Graphics node: version data, clocks, viewports,
// random streams seeded from the startup time, and the five surface sprites.
std::int32_t __cdecl graphics_startup(void*) {
    load_version_data();
    default_timer_clock.set(1.0f);
    process_graphics.clear_color = 0xFF000000;
    process_graphics.initialize_viewports();
    process_graphics.apply_render_offset();
    process_graphics.startup_seed = timeGetTime();
    script_random.seed(process_graphics.startup_seed);
    progress_random.seed(process_graphics.startup_seed);
    half_seed_random.seed(process_graphics.startup_seed >> 1);
    third_seed_random.seed(process_graphics.startup_seed / 3);
    create_fps_task();
    create_input();
    current_animation_pool->load_resources();
    process_graphics.scene_surface_sprite = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:233 SprtInf");
    process_graphics.overlay_surface_sprite = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:234 SprtInf");
    process_graphics.front_surface_sprite = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:235 SprtInf");
    process_graphics.game_frame_sprite = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:236 SprtInf");
    process_graphics.menu_frame_sprite = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:237 SprtInf");
    graphics_scene_draw_hook = nullptr;
    graphics_overlay_draw_hook = nullptr;
    return 0;
}

std::int32_t register_graphics_chain() {
    Graphics* graphics = &process_graphics;
    graphics->reset_view_selection();
    graphics->unread_chain_word = 0;
    std::int32_t result;
    funcChainInf* node = process_chain->create(graphics_update);
    node->set_userdata(graphics);
    node->set_before_insert(graphics_startup);
    node->enable();
    if ((result = process_chain->insert_update(node, update_priority::graphics)) != 0) {
        return result;
    }
    register_draw(draw_priority::graphics_begin_frame, graphics_begin_frame, graphics);
    register_draw(draw_priority::graphics_draw_world, graphics_draw_world, graphics);
    register_draw(draw_priority::graphics_draw_scene, graphics_draw_scene, graphics);
    register_draw(draw_priority::graphics_clear_scene_depth, graphics_clear_scene_depth, graphics);
    register_draw(draw_priority::graphics_draw_overlay, graphics_draw_overlay, graphics);
    register_draw(draw_priority::graphics_clear_overlay_depth, graphics_clear_overlay_depth, graphics);
    register_draw(draw_priority::graphics_draw_front, graphics_draw_front, graphics);
    register_draw(draw_priority::graphics_select_backbuffer, graphics_select_backbuffer, graphics);
    register_draw(draw_priority::graphics_draw_frame, graphics_draw_frame, graphics);
    register_draw(draw_priority::graphics_clear_view_points, graphics_clear_view_points, graphics);
    process_graphics.get_device()->GetBackBuffer(
        0, 0, D3DBACKBUFFER_TYPE_MONO,
        reinterpret_cast<IDirect3DSurface9**>(&process_graphics.back_buffer));
    return 0;
}


std::int32_t SprtInf::submit_draw() {
    return current_animation_pool->draw(this);
}

// The scene, overlay, front and frame passes each draw one surface sprite
// with alpha test off and depth writes disabled; scene and overlay can be
// replaced by a hook.
std::int32_t __cdecl graphics_draw_scene(void*) {
    if (process_graphics.scene_target != nullptr) {
        if (graphics_scene_draw_hook == nullptr) {
            process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            graphics_disable_depth_writes(&process_graphics);
            process_graphics.set_clip(3);
            process_graphics.scene_surface_sprite->submit_draw();
            process_graphics.scene_surface_sprite->set_packed_color(0xFFFFFFFF);
            current_animation_pool->select_renderer_group(0x29);
            current_animation_pool->flush_draws();
            process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        } else {
            graphics_scene_draw_hook();
        }
    }
    return chain_action::continue_chain;
}

std::int32_t __cdecl graphics_draw_overlay(void*) {
    if (process_graphics.scene_target != nullptr) {
        if (graphics_overlay_draw_hook == nullptr) {
            process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            graphics_disable_depth_writes(&process_graphics);
            process_graphics.set_clip(3);
            process_graphics.overlay_surface_sprite->submit_draw();
            process_graphics.overlay_surface_sprite->set_packed_color(0xFFFFFFFF);
            current_animation_pool->flush_draws();
            process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        } else {
            graphics_overlay_draw_hook();
        }
    }
    return chain_action::continue_chain;
}

std::int32_t __cdecl graphics_draw_front(void*) {
    if (process_graphics.scene_target != nullptr) {
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        graphics_disable_depth_writes(&process_graphics);
        process_graphics.front_surface_sprite->submit_draw();
        current_animation_pool->flush_draws();
        process_graphics.front_surface_sprite->set_packed_color(0xFFFFFFFF);
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    }
    return chain_action::continue_chain;
}

// The game and next-stage scenes draw the game frame; every other scene
// draws the menu frame.
std::int32_t __cdecl graphics_draw_frame(void*) {
    if (process_graphics.scene_target != nullptr) {
        current_animation_pool->select_draw_layer(0x1F, 0);
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        if (process_graphics.next_scene_value() == scene::game || process_graphics.next_scene_value() == scene::next_stage) {
            process_graphics.game_frame_sprite->submit_draw();
            process_graphics.game_frame_sprite->set_packed_color(0xFFFFFFFF);
        } else {
            process_graphics.menu_frame_sprite->submit_draw();
            process_graphics.menu_frame_sprite->set_packed_color(0xFFFFFFFF);
        }
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    }
    return chain_action::continue_chain;
}

// Composites the offscreen world target onto the 416x480 frame of viewport 3:
// an opaque-black quad drawn with alpha-only blending, then the second
// offscreen target is bound and cleared for the overlay passes.
std::int32_t __cdecl graphics_draw_world(void*) {
    if (process_graphics.scene_target != nullptr) {
        process_graphics.set_render_state(0x17, 8);
        current_animation_pool->flush_draws();
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        process_graphics.get_device()->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, TRUE);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
        SpriteColoredVertex vertices[4];
        vertices[3].position = FVector(static_cast<float>(process_graphics.viewports[3].viewport.x),
                                       static_cast<float>(process_graphics.viewports[3].viewport.y), 0.0f);
        vertices[2].position = vertices[3].position;
        vertices[1].position = vertices[2].position;
        vertices[0].position = vertices[1].position;
        vertices[1].position.x += static_cast<float>(process_graphics.viewports[3].viewport.width);
        vertices[2].position.y += static_cast<float>(process_graphics.viewports[3].viewport.height);
        vertices[3].position.x += static_cast<float>(process_graphics.viewports[3].viewport.width);
        vertices[3].position.y += static_cast<float>(process_graphics.viewports[3].viewport.height);
        vertices[3].reciprocal_w = 1.0f;
        vertices[2].reciprocal_w = 1.0f;
        vertices[1].reciprocal_w = 1.0f;
        vertices[0].reciprocal_w = 1.0f;
        vertices[0].color = 0xFF000000;
        vertices[1].color = 0xFF000000;
        vertices[2].color = 0xFF000000;
        vertices[3].color = 0xFF000000;
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
        process_graphics.get_device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        process_graphics.get_device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices,
                                                       sizeof(SpriteColoredVertex));
        process_graphics.get_device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        process_graphics.get_device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        current_animation_pool->invalidate_blend_mode_cache();
        process_graphics.get_device()->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_SRCALPHA);
        process_graphics.get_device()->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);
        process_graphics.get_device()->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
        {
            current_animation_pool->flush_draws();
            process_graphics.get_device()->SetRenderTarget(
                0, static_cast<IDirect3DSurface9*>(process_graphics.overlay_target));
            // The rectangle is filled but the clear covers the whole target.
            D3DRECT rect;
            rect.x1 = process_graphics.viewports[3].viewport.x;
            rect.y1 = process_graphics.viewports[3].viewport.y;
            rect.x2 = process_graphics.viewports[3].viewport.x + process_graphics.viewports[3].viewport.width;
            rect.y2 = process_graphics.viewports[3].viewport.y + process_graphics.viewports[3].viewport.height;
            process_graphics.get_device()->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                                                 process_graphics.clear_color, 1.0f, 0);
        }
    }
    return chain_action::continue_chain;
}

IDirect3DTexture9* SprtGroupInf::loaded_texture(std::int32_t index) {
    return textures[index].texture;
}

void SprtInf::set_filter_mode(std::uint8_t value) {
    base.flags.render_bits.filter_mode = value;
}

// Acquires the back buffer and both offscreen surfaces, then binds the five
// surface sprites to the scripts for the current frame width. Once the
// offscreen targets exist, viewport 3 is reset from viewport 0 instead.
void Graphics::create_surface_targets() {
    if (scene_target == nullptr) {
        if (back_buffer == nullptr) {
            if (get_device()->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO,
                                            reinterpret_cast<IDirect3DSurface9**>(&back_buffer)) != D3D_OK) {
                return;
            }
        }
        text_anm->loaded_texture(0)->GetSurfaceLevel(
            0, reinterpret_cast<IDirect3DSurface9**>(&scene_target));
        text_anm->loaded_texture(1)->GetSurfaceLevel(
            0, reinterpret_cast<IDirect3DSurface9**>(&overlay_target));
        if (!animation_draw_enabled(scene_surface_sprite)) {
            if (window_state.scaled_width == 640) {
                text_anm->bind_animation(scene_surface_sprite, 0, nullptr);
                text_anm->bind_animation(overlay_surface_sprite, 7, nullptr);
                text_anm->bind_animation(front_surface_sprite, 4, nullptr);
                text_anm->bind_animation(game_frame_sprite, 10, nullptr);
                text_anm->bind_animation(menu_frame_sprite, 13, nullptr);
            } else if (window_state.scaled_width == 960) {
                text_anm->bind_animation(scene_surface_sprite, 1, nullptr);
                text_anm->bind_animation(overlay_surface_sprite, 8, nullptr);
                text_anm->bind_animation(front_surface_sprite, 5, nullptr);
                text_anm->bind_animation(game_frame_sprite, 11, nullptr);
                text_anm->bind_animation(menu_frame_sprite, 14, nullptr);
            } else if (window_state.scaled_width == 1280) {
                text_anm->bind_animation(scene_surface_sprite, 2, nullptr);
                text_anm->bind_animation(overlay_surface_sprite, 9, nullptr);
                text_anm->bind_animation(front_surface_sprite, 6, nullptr);
                text_anm->bind_animation(game_frame_sprite, 12, nullptr);
                text_anm->bind_animation(menu_frame_sprite, 15, nullptr);
            }
        }
        if (window_state.scale == 1.5f) {
            front_surface_sprite->set_filter_mode(anm_filter_mode::linear);
        }
    } else {
        viewports[3] = viewports[0];
    }
}

// Opens th20.dat and loads the version record; both failures are reported
// to the diagnostic log and return -1.
std::int32_t load_version_data() {
    if (archive_owner.open("th20.dat")) {
        char name[128];
        std::int32_t size;
        sprintf_s(name, sizeof(name), "th20_%.4x%c.ver", 0x100, 'a');
        process_graphics.dynamic_buffer = read_game_resource(name, &size, 0);
        process_graphics.version_data_size = size;
        if (process_graphics.dynamic_buffer == nullptr) {
            // "error : データとゲームのバージョンが違います\r\n"
            report_log_error(&diagnostic_log,
                             "error : \x83\x66\x81\x5b\x83\x5e\x82\xc6\x83\x51\x81\x5b\x83\x80\x82\xcc"
                             "\x83\x6f\x81\x5b\x83\x57\x83\x87\x83\x93\x82\xaa\x88\xe1\x82\xa2\x82\xdc"
                             "\x82\xb7\r\n");
            return -1;
        }
    } else {
        // "error : データファイルが存在しません\r\n"
        report_log_error(&diagnostic_log,
                         "error : \x83\x66\x81\x5b\x83\x5e\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xaa"
                         "\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n");
        return -1;
    }
    return 0;
}

} // namespace th20
