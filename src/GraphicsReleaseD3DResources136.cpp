// Whole original 136B/35-i386 Graphics D3D9 resource recovery at 0x004DD840.
// Original PE absolute resource fields are genuinely process Graphics
// global owner +0x19C/+0x1A0/+0x1A4, each a real IUnknown resource.
// Release through the COM vtable, clear each slot and the primary again.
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
