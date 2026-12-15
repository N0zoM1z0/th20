// Original 0x004199A0 entire 164B Window Present/Reset Boss.
// Genuine scoped IDirect3DDevice9::Present and separately acquired
// Reset device lifetime naturally reproduce native MSVC compiler NOP.
// Borrowed original Graphics/Renderer process globals, not new objects.
#include "AnimationRuntimeOwner.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void __cdecl window_frame_initialize_41a2c0();
void __cdecl window_frame_clock_dispatch_4193c0();
void WindowState::present_immediately() {
    prepare_present();
    {
        IDirect3DDevice9* device=process_graphics.get_device();
        if (device->Present(nullptr,nullptr,nullptr,nullptr)<0) {
            process_graphics.release_surface_targets();
            current_animation_pool->frame_lost_41dbe0();
            IDirect3DDevice9* reset_device=process_graphics.get_device();
            reset_device->Reset(&process_graphics.presentation);
            current_animation_pool->frame_restored_41d9f0();
            process_graphics.create_surface_targets();
            window_frame_initialize_41a2c0();
            process_graphics.device_reset_status=2;
        }
    }
    window_frame_clock_dispatch_4193c0();
}
}
