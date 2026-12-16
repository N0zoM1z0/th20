// Releases the surface targets scene_target, overlay_target and back_buffer
// (0x004DD840) before a device Reset, clearing each slot.
#include "Graphics.hpp"
namespace th20 {
void Graphics::release_surface_targets() {
    if (process_graphics.scene_target != nullptr) {
        process_graphics.scene_target->Release();
        process_graphics.scene_target = nullptr;
    }
    if (process_graphics.overlay_target != nullptr) {
        process_graphics.overlay_target->Release();
        process_graphics.overlay_target = nullptr;
    }
    if (process_graphics.back_buffer != nullptr) {
        process_graphics.back_buffer->Release();
        process_graphics.back_buffer = nullptr;
    }
    process_graphics.scene_target = nullptr;
}
}
