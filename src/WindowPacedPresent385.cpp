// Whole original 385B Window paced D3D9 Present/Reset Boss, native
// 0x00419A50. Uses true WindowState clock fields, actual 1/60 timing,
// Win32 Sleep, screenshot scene and genuine Direct3D9 COM methods.
// Original 0x00419A50 Window per-frame D3D9 present with pacing branch.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include <windows.h>
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void __cdecl window_frame_initialize();
void __cdecl window_frame_clock_dispatch();
void WindowState::present_paced() {
    current_time=current_seconds();
    if (process_graphics.configuration.presentation_mode==1
        && current_time-previous_draw_time <
            constants::one_double/constants::sixty_double
        && current_time-previous_draw_time > constants::zero_double) {
        std::int32_t wait_milliseconds=static_cast<std::int32_t>(
            (constants::one_double/constants::sixty_double+
                previous_draw_time-current_time)*
                constants::one_thousand_double-constants::window_pacing_bias);
        if (wait_milliseconds>0) Sleep(wait_milliseconds);
    }
    current_draw_time=current_seconds();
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
    previous_draw_time=current_seconds();
    window_frame_clock_dispatch();
}
}
