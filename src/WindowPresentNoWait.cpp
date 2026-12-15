// Immediate Present (0x004199A0), resetting the device if it was lost.
#include "SprtCtrlInf.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void __cdecl window_frame_initialize();
void __cdecl window_frame_clock_dispatch();
void WindowState::present_immediately() {
    prepare_present();
    {
        IDirect3DDevice9* device=process_graphics.get_device();
        if (device->Present(nullptr,nullptr,nullptr,nullptr)<0) {
            process_graphics.release_surface_targets();
            current_animation_pool->frame_lost();
            IDirect3DDevice9* reset_device=process_graphics.get_device();
            reset_device->Reset(&process_graphics.presentation);
            current_animation_pool->frame_restored();
            process_graphics.create_surface_targets();
            window_frame_initialize();
            process_graphics.device_reset_status=2;
        }
    }
    window_frame_clock_dispatch();
}
}
