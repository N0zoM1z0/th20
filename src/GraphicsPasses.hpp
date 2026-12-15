#pragma once

#include <cstdint>

namespace th20 {

// Graphics frame-chain callbacks registered by register_graphics_chain.
// Callbacks without a body here are native functions still under review.
std::int32_t __cdecl graphics_update(void* graphics);
std::int32_t __cdecl graphics_startup(void* graphics);
std::int32_t __cdecl graphics_begin_frame(void* graphics);
std::int32_t __cdecl graphics_draw_world(void* graphics);
std::int32_t __cdecl graphics_draw_scene(void* graphics);
std::int32_t __cdecl graphics_clear_scene_depth(void* graphics);
std::int32_t __cdecl graphics_draw_overlay(void* graphics);
std::int32_t __cdecl graphics_clear_overlay_depth(void* graphics);
std::int32_t __cdecl graphics_draw_front(void* graphics);
std::int32_t __cdecl graphics_select_backbuffer(void* graphics);
std::int32_t __cdecl graphics_draw_frame(void* graphics);
std::int32_t __cdecl graphics_clear_view_points(void* graphics);
std::int32_t register_graphics_chain();
// Optional replacements for the scene and overlay passes; cleared at startup.
extern void (*graphics_scene_draw_hook)();
extern void (*graphics_overlay_draw_hook)();
std::int32_t load_version_data();

} // namespace th20
