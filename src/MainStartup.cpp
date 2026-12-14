#include "Graphics.hpp"
#include "GraphicsPasses.hpp"
#include "WindowState.hpp"
#include "NativeWindowFrameScheduleView.hpp"
#include "NativeCardClockViews.hpp"
#include "NativeGlyphFontResources.hpp"
#include "AnimationRendererStorage.hpp"
#include "FunctionChainController.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "SoundInf.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <cfenv>
#include <memory_resource>
#include <cstring>
#include <limits>

extern "C" BOOL WINAPI WINNLSEnableIME(HWND, BOOL);

namespace th20 {

std::int32_t initialize_instance_mutex(HINSTANCE);
void show_startup_dialog(HINSTANCE);
std::int32_t initialize_legacy_joysticks();
void clear_keyboard_toggles();
std::int32_t initialize_direct3d();
std::int32_t configure_graphics_device(std::int32_t);
void window_frame_initialize_41a2c0();
std::int32_t shutdown_graphics_4dd490(Graphics*);

struct NativeFrameGraphicsView {
    void frame_recover_4dd840();
};

// These specializations own the complete native renderer, not the borrowed view.
extern template AnimationRendererStorage* DiagnosticAllocator::allocate_object<AnimationRendererStorage>(const char*);
extern template void DiagnosticAllocator::release_object<AnimationRendererStorage>(AnimationRendererStorage*);
extern template void DiagnosticAllocator::release_object<FunctionChainController>(FunctionChainController*);

} // namespace th20

// The original WinMain at 0x0041E7D0, entered from the static CRT's
// WinMainCRTStartup (it reads the narrow command line).
int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int) {
    using namespace th20;
    std::int32_t status = 0;
    MSG message;
    int restart_messages;
    window_state.instance = instance;
    window_state.startup_status = 0;
    timeBeginPeriod(1);
    std::fesetround(FE_TONEAREST);
    process_locks.enable();
    {
        auto* allocator = new DiagnosticAllocator;
        process_allocator = allocator;
    }
    DebugMemoryResource resource;
    std::pmr::set_default_resource(&resource);
    report_log_message(&diagnostic_log, "\x93\x8c\x95\xfb\x93\xae\x8d\xec\x8bL\x98^ --------------------------------------------- \r\n");
    if (initialize_instance_mutex(instance) == -1)
        goto cleanup;
    process_graphics.set_instance_handle(instance);
    if (window_state.initialize_paths()) {
        report_log_error(&diagnostic_log, "\x83Z\x81[\x83u\x83""f\x81[\x83^\x82\xaa\x95\xdb\x91\xb6\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n");
        goto cleanup;
    }
    if (process_graphics.load_configuration("th20.cfg"))
        goto cleanup;
    initialize_legacy_joysticks();
    clear_keyboard_toggles();
    show_startup_dialog(instance);
    if (window_state.flags.bits.field_3_4)
        goto cleanup;
    window_state.display_mode_value = process_graphics.configuration.saved_display_mode;
    // Native startup discards the result of the shared all-ones return
    // helper. numeric_limits::max is an independently identified folded
    // source identity; the original spelling at this call remains unknown.
    (void)(std::numeric_limits<std::uint32_t>::max)();
    initialize_glyph_fonts();

restart:
    if (initialize_direct3d())
        goto cleanup;
    if (window_state.create_window(instance))
        goto cleanup;
    if (window_state.initialize_graphics_device())
        goto cleanup;
    process_chain = process_allocator->allocate_object<FunctionChainController>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\main.cpp:172 FuncCtrlInf");
    current_animation_pool = process_allocator->allocate_object<AnimationRendererStorage>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\main.cpp:173 SprtCtrlInf");
    if (!process_graphics.windowed() || process_graphics.uses_desktop_display_mode()) {
        WINNLSEnableIME(nullptr, FALSE);
        do {} while (ShowCursor(FALSE) >= 0);
        SetCursor(nullptr);
    }
    window_state.clock_offset = 0;
    window_state.next_update_time = reinterpret_cast<NativeCardWindowTimeView&>(window_state).current_seconds_41cb10();
    window_state.current_time = window_state.next_update_time;
    window_state.previous_time = window_state.current_time;
    window_state.current_draw_time = reinterpret_cast<NativeCardWindowTimeView&>(window_state).current_seconds_41cb10();
    window_state.previous_draw_time = window_state.current_draw_time;
    bring_window_to_foreground(window_state.window);
    status = register_graphics_chain();
    if (status) {
        if (status == -1)
            goto retire;
        else {
            status = 2;
            goto retire;
        }
    }
    status = 0;
    window_state.set_draw_counter(-4);
    window_state.flags.bits.started = 1;
    while (!window_state.quit_requested) {
        if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        } else {
            if (!process_graphics.get_device())
                continue;
            auto* device = process_graphics.get_device();
            HRESULT cooperative = device->TestCooperativeLevel();
            if (cooperative == D3D_OK) {
                if (window_state.needs_device_reset())
                    goto reset_device;
                if (window_state.flags.bits.unlimited) {
                    status = reinterpret_cast<NativeWindowFrameScheduleView&>(window_state).frame_controller_step_419c20();
                    if (status)
                        goto retire;
                } else if (process_graphics.presentation.PresentationInterval == D3DPRESENT_INTERVAL_ONE &&
                           !process_graphics.configuration.frame_skip) {
                    status = reinterpret_cast<NativeWindowFrameScheduleView&>(window_state).frame_controller_paced_41a030();
                    if (status)
                        goto retire;
                } else {
                    status = reinterpret_cast<NativeWindowFrameScheduleView&>(window_state).frame_controller_no_wait_419de0();
                    if (status)
                        goto retire;
                }
                process_graphics.flags.bit3 = 0;
            } else if (cooperative == D3DERR_DEVICENOTRESET) {
        reset_device:
                window_state.set_reset_delay(10);
                if (window_state.needs_device_reset()) {
                    if (window_state.display_mode() <= 2) {
                        GetWindowRect(window_state.window, &process_graphics.window_rectangle);
                        process_graphics.presentation.Windowed = FALSE;
                        if (!process_graphics.configuration.alternate_pixel_format)
                            process_graphics.presentation.BackBufferFormat = D3DFMT_A8R8G8B8;
                        else
                            process_graphics.presentation.BackBufferFormat = D3DFMT_R5G6B5;
                    } else {
                        process_graphics.presentation.BackBufferFormat = process_graphics.adapter_mode.Format;
                        process_graphics.presentation.FullScreen_RefreshRateInHz = 0;
                        process_graphics.presentation.Windowed = TRUE;
                    }
                    window_state.compute_layout(0);
                }
                reinterpret_cast<NativeFrameGraphicsView&>(process_graphics).frame_recover_4dd840();
                current_animation_pool->frame_lost_41dbe0();
                if (configure_graphics_device(1))
                    goto retire;
                window_frame_initialize_41a2c0();
                current_animation_pool->frame_restored_41d9f0();
                process_graphics.reset_countdown = 3;
                process_graphics.flags.bit3 = 1;
                if (window_state.needs_device_reset()) {
                    process_graphics.apply_render_offset();
                    if (window_state.display_mode() == 8 || window_state.display_mode() == 9) {
                        SetWindowLongW(window_state.window, GWL_STYLE, 0);
                        ShowWindow(window_state.window, SW_SHOW);
                        int width = window_state.client_width;
                        int height = window_state.client_height;
                        ecl_diagnostic_hint("%d, %d\n", width, height);
                        SetWindowPos(window_state.window, nullptr, 0, 0,
                            width, height, SWP_SHOWWINDOW);
                        WINNLSEnableIME(nullptr, FALSE);
                        do {} while (ShowCursor(FALSE) >= 0);
                        SetCursor(nullptr);
                        window_state.cursor_latch = 0;
                    } else if (window_state.display_mode() == 3) {
                        SetWindowLongW(window_state.window, GWL_STYLE, WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
                        int width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + window_state.client_width;
                        int height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + window_state.client_height + GetSystemMetrics(SM_CYCAPTION);
                        SetWindowPos(window_state.window, nullptr, process_graphics.window_rectangle.left,
                            process_graphics.window_rectangle.top, width, height, SWP_SHOWWINDOW | SWP_FRAMECHANGED);
                        ShowWindow(window_state.window, SW_SHOWNORMAL);
                        WINNLSEnableIME(nullptr, TRUE);
                        do {} while (ShowCursor(TRUE) < 0);
                    } else {
                        int width = window_state.scaled_width;
                        int height = window_state.scaled_height;
                        SetWindowLongW(window_state.window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
                        SetWindowPos(window_state.window, nullptr, 0, 0, width, height, SWP_FRAMECHANGED);
                        WINNLSEnableIME(nullptr, FALSE);
                        do {} while (ShowCursor(FALSE) >= 0);
                        SetCursor(nullptr);
                        window_state.cursor_latch = 0;
                    }
                }
                GetWindowRect(window_state.window, &process_graphics.window_rectangle);
                process_graphics.create_surface_targets_4dbd70();
                window_state.set_device_reset(0);
            }
        }
    }
retire:
    process_graphics.configuration.saved_display_mode = window_state.display_mode();
    if (process_graphics.configuration.saved_display_mode >= 3) {
        GetWindowRect(window_state.window, &process_graphics.window_rectangle);
        process_graphics.configuration.saved_window_x = process_graphics.window_rectangle.left;
        process_graphics.configuration.saved_window_y = process_graphics.window_rectangle.top;
    }
    shutdown_graphics_4dd490(&process_graphics);
    process_allocator->release_object(process_chain);
    process_chain = nullptr;
cleanup:
    process_sound.shutdown();
    process_allocator->release_object(static_cast<AnimationRendererStorage*>(current_animation_pool));
    current_animation_pool = nullptr;
    if (process_graphics.resource_19c) {
        process_graphics.resource_19c->Release();
        process_graphics.resource_19c = nullptr;
    }
    if (process_graphics.resource_1a0) {
        process_graphics.resource_1a0->Release();
        process_graphics.resource_1a0 = nullptr;
    }
    if (process_graphics.resource_1a4) {
        process_graphics.resource_1a4->Release();
        process_graphics.resource_1a4 = nullptr;
    }
    process_graphics.release_device();
    process_graphics.release_direct3d();
    if (window_state.window) {
        ShowWindow(window_state.window, SW_HIDE);
        DestroyWindow(window_state.window);
        window_state.window = nullptr;
    }
    do {} while (ShowCursor(TRUE) < 0);
    if (status == 2) {
        diagnostic_log.clear_text();
        report_log_message(&diagnostic_log, "\x8d\xc4\x8bN\x93\xae\x82\xf0\x97v\x82\xb7\x82\xe9\x83I\x83v\x83V\x83\x87\x83\x93\x82\xaa\x95\xcf\x8dX\x82\xb3\x82\xea\x82\xbd\x82\xcc\x82\xc5\x8d\xc4\x8bN\x93\xae\x82\xb5\x82\xdc\x82\xb7\r\n");
        if (!process_graphics.windowed())
            WINNLSEnableIME(nullptr, TRUE);
        restart_messages = 0;
        while (restart_messages < 60) {
            if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            ++restart_messages;
        }
        process_graphics.flags.bits5_6 = 0;
        goto restart;
    }
    {
        process_graphics.configuration.save();
        timeEndPeriod(1);
    }
    char log_path[4096];
    strcpy_s(log_path, sizeof(log_path), window_state.user_data_directory);
    strcat_s(log_path, sizeof(log_path), "log.txt");
    {
        diagnostic_log.show_errors();
    }
    window_state.restore_system_settings();
    delete process_allocator;
    process_locks.disable();
    return 0;
}
