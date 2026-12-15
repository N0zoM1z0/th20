// Whole original 385B Window paced D3D9 Present/Reset Boss, native
// 0x00419A50. Uses true WindowState clock fields, actual 1/60 timing,
// Win32 Sleep, screenshot scene and genuine Direct3D9 COM methods.
// Original 0x00419A50 Window per-frame D3D9 present with pacing branch.
#include "AnimationRuntimeOwner.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include <windows.h>
#include <cstdint>
#include <d3d9.h>
namespace th20 {
extern const double native_scheduler_one_56c468;
extern const double native_scheduler_sixty_56c470;
extern const double native_scheduler_thousand_56cd88;
extern const double native_window_pacing_minimum_56cd50;
extern const double native_window_pacing_bias_56cd80;
void __cdecl window_frame_initialize_41a2c0();
void __cdecl window_frame_clock_dispatch_4193c0();
void WindowState::present_paced() {
    current_time=current_seconds();
    if (process_graphics.configuration.presentation_mode==1
        && current_time-previous_draw_time <
            native_scheduler_one_56c468/native_scheduler_sixty_56c470
        && current_time-previous_draw_time > native_window_pacing_minimum_56cd50) {
        std::int32_t wait_milliseconds=static_cast<std::int32_t>(
            (native_scheduler_one_56c468/native_scheduler_sixty_56c470+
                previous_draw_time-current_time)*
                native_scheduler_thousand_56cd88-native_window_pacing_bias_56cd80);
        if (wait_milliseconds>0) Sleep(wait_milliseconds);
    }
    current_draw_time=current_seconds();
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
    previous_draw_time=current_seconds();
    window_frame_clock_dispatch_4193c0();
}
}
