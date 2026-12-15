// Scheduled Present: waits for vertical blank using GetRasterStatus, sleeps
// the adaptive budget, then presents and resets the device if it was lost.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <d3d9.h>
#include <cstdint>
namespace th20 {
void __cdecl window_frame_clock_dispatch();
void __cdecl window_frame_initialize();

void WindowState::present_scheduled() {
    current_time=current_seconds();
    sleep_budget=static_cast<std::int32_t>(
        ((constants::one_double/constants::sixty_double+
          previous_draw_time-current_time)*constants::one_thousand_double)-
        constants::scheduler_bias);

    if (active_present_sleep()->current_ms >= sleep_budget) {
        if (sleep_budget >= 0)
            active_present_sleep()->current_ms=sleep_budget;
        else active_present_sleep()->current_ms=0;
        active_present_sleep()->stable_frames=0;
    } else {
        ++active_present_sleep()->stable_frames;
        if (active_present_sleep()->stable_frames >= 15) {
            if (active_present_sleep()->current_ms < active_present_sleep()->maximum_ms)
                ++active_present_sleep()->current_ms;
            active_present_sleep()->stable_frames=0;
        }
    }
    if (sleep_budget < 0) sleep_budget=0;

    // Raster status; InVBlank and ScanLine are read each poll.
    D3DRASTER_STATUS raster{};
    raster.ScanLine=0;
    const double now=current_seconds();
    if (now < current_draw_time)
        current_draw_time=now;
    if (now-current_draw_time < constants::scheduler_refresh_interval) {
        if (process_graphics.windowed()==0) {
            std::uint32_t captured_scanline=0;
            while (current_seconds()-current_draw_time < constants::scheduler_poll_interval)
                Sleep(1);
            raster.InVBlank=FALSE;
            while (1) {
                captured_scanline=raster.ScanLine;
                IDirect3DDevice9* device=process_graphics.get_device();
                if (device->GetRasterStatus(0,&raster)!=D3D_OK) break;
                if (raster.InVBlank!=FALSE) break;
            }
        }
    } else {
        if (active_present_sleep()->current_ms>0) --active_present_sleep()->current_ms;
    }

    current_draw_time=current_seconds();
    prepare_present();
    {
        IDirect3DDevice9* device=process_graphics.get_device();
        if (device->Present(nullptr,nullptr,nullptr,nullptr)<0) {
            process_graphics.release_surface_targets();
            current_animation_pool->frame_lost();
            {
                IDirect3DDevice9* reset_device=process_graphics.get_device();
                if (reset_device->Reset(&process_graphics.presentation)==D3D_OK) {
                    current_animation_pool->frame_restored();
                    process_graphics.create_surface_targets();
                    window_frame_initialize();
                    process_graphics.device_reset_status=2;
                }
            }
        }
    }
    window_frame_clock_dispatch();
    const double clock_sample_after_present=current_seconds();
    if (active_present_sleep()->current_ms>0) {
        timeBeginPeriod(1);
        Sleep(active_present_sleep()->current_ms);
        timeEndPeriod(1);
    }
    previous_draw_time=current_seconds();
}
}
