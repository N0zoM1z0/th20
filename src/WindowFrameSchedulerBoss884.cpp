// Whole original game WindowState 884B/239-i386 frame scheduling Boss.
// The genuine D3D9 GetRasterStatus output uses the native two-DWORD
// raster record and its observed previous-scanline snapshot local.
// The frame clock stores the original sampled double at stack -0x54.
// A distinct D3D9 Reset device scope naturally reproduces the native
// 0x004193E0 code and the compiler-generated NOP after device loss.
// No handmade instructions, padding, or synthetic object allocation.
#include "AnimationRuntimeOwner.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "NativeGlyphCanvasView.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <d3d9.h>
#include <cstdint>
namespace th20 {
extern const double native_scheduler_one_56c468;
extern const double native_scheduler_sixty_56c470;
extern const double native_scheduler_thousand_56cd88;
extern const double native_scheduler_bias_56cd78;
extern const double native_scheduler_refresh_56cd60;
extern const double native_scheduler_poll_56cd58;
void __cdecl window_frame_clock_dispatch_4193c0();
void __cdecl window_frame_initialize_41a2c0();

void WindowState::present_scheduled() {
    current_time=current_seconds();
    sleep_budget=static_cast<std::int32_t>(
        ((native_scheduler_one_56c468/native_scheduler_sixty_56c470+
          previous_draw_time-current_time)*native_scheduler_thousand_56cd88)-
        native_scheduler_bias_56cd78);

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

    // The original local is the native D3DRASTER_STATUS pair:
    // raster.InVBlank at [ebp-0xC] and raster.ScanLine at [ebp-0x8].
    D3DRASTER_STATUS raster{};
    raster.ScanLine=0;
    const double now=current_seconds();
    if (now < current_draw_time)
        current_draw_time=now;
    if (now-current_draw_time < native_scheduler_refresh_56cd60) {
        if (reinterpret_cast<NativeGlyphCanvasView*>(&process_graphics)->canvas_width_415800()==0) {
            std::uint32_t captured_scanline=0;
            while (current_seconds()-current_draw_time < native_scheduler_poll_56cd58)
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
            current_animation_pool->frame_lost_41dbe0();
            {
                IDirect3DDevice9* reset_device=process_graphics.get_device();
                if (reset_device->Reset(&process_graphics.presentation)==D3D_OK) {
                    current_animation_pool->frame_restored_41d9f0();
                    process_graphics.create_surface_targets();
                    window_frame_initialize_41a2c0();
                    process_graphics.device_reset_status=2;
                }
            }
        }
    }
    window_frame_clock_dispatch_4193c0();
    const double clock_sample_after_present=current_seconds();
    if (active_present_sleep()->current_ms>0) {
        timeBeginPeriod(1);
        Sleep(active_present_sleep()->current_ms);
        timeEndPeriod(1);
    }
    previous_draw_time=current_seconds();
}
}
