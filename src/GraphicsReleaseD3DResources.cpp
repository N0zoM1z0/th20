// Releases the three surface targets at Graphics +0x19C/+0x1A0/+0x1A4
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
