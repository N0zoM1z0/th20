#include "SystemProtocol.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "DiagnosticLog.hpp"
#include <Windows.h>
#include <d3d9.h>
#include <cstring>

namespace th20 {

void window_frame_initialize();
graphics_api::Direct3D* Graphics::get_direct3d() const { return direct3d; }
void Graphics::set_direct3d(graphics_api::Direct3D* value) { direct3d = value; }
graphics_api::Device** Graphics::device_slot() { return &device; }

void Graphics::release_direct3d() {
    if (direct3d) {
        direct3d->Release();
        direct3d = nullptr;
    }
}
void Graphics::release_device() {
    if (device) {
        device->Release();
        device = nullptr;
    }
}

std::int32_t initialize_direct3d() {
    process_graphics.set_direct3d(Direct3DCreate9(D3D_SDK_VERSION));
    if (!process_graphics.get_direct3d()) {
        report_log_error(&diagnostic_log, "Direct3D \x83I\x83u\x83W\x83\x46\x83N\x83g\x82\xcd\x89\xbd\x8c\xcc\x82\xa9\x8d\xec\x90\xac\x8fo\x97\x88\x82\xc8\x82\xa9\x82\xc1\x82\xbd\x0d\x0a");
        return 1;
    }
    DEVMODEW mode;
    std::memset(&mode,0,sizeof(mode));
    mode.dmPelsWidth = 0;
    EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &mode);
    window_state.display_width = mode.dmPelsWidth;
    window_state.display_height = mode.dmPelsHeight;
    window_state.client_width = window_state.display_width;
    window_state.client_height = window_state.display_height;
    return 0;
}

std::int32_t create_graphics_device(D3DPRESENT_PARAMETERS* presentation) {
    process_graphics.flags.hardware_vertex_processing = 0;
    if (process_graphics.reference_rasterizer_enabled())
        goto reference_device;
    {
        if (process_graphics.get_direct3d()->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,
            window_state.window_handle(),D3DCREATE_HARDWARE_VERTEXPROCESSING,
            presentation,process_graphics.device_slot()) == D3D_OK) {
            process_graphics.flags.hardware_vertex_processing = 1;
            return 0;
        }
        if (process_graphics.get_direct3d()->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,
            window_state.window_handle(),D3DCREATE_SOFTWARE_VERTEXPROCESSING,
            presentation,process_graphics.device_slot()) == D3D_OK)
            return 0;
    }
reference_device:
    if (process_graphics.get_direct3d()->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_REF,
        window_state.window_handle(),D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        presentation,process_graphics.device_slot()) == D3D_OK)
        return 0;
    return 1;
}

std::int32_t display_resolutions[16][2] = {
    {640,480}, {960,720}, {1024,768}, {1152,864}, {1280,960}, {1280,1024},
    {1600,1024}, {1600,1200}, {1920,1080}, {1920,1200}, {1920,1440},
    {2048,1152}, {2048,1536}, {2560,1440}, {2560,1600}, {3840,2160}
};

std::int32_t configure_graphics_device(std::int32_t reset) {
    std::int32_t retried = 0;
    D3DPRESENT_PARAMETERS presentation = process_graphics.presentation;
    if (process_graphics.configuration.presentation_mode == frame_pacing::immediate) {
        window_state.flags.bits.unlimited = 0;
        presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    } else {
        presentation.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    }
retry_resolutions:
    std::uint32_t index;
    for (index = 0; index < 16; ++index) {
        if (index == 0 && (window_state.display_mode() == display_mode::desktop_snapped || window_state.display_mode() == display_mode::desktop_stretched)) {
            presentation.BackBufferWidth = window_state.viewport_width;
            presentation.BackBufferHeight = window_state.viewport_height;
            goto attempt_resolution;
        }
        {
            if (display_resolutions[index][0] < window_state.scaled_width ||
                display_resolutions[index][1] < window_state.scaled_height)
                continue;
            presentation.BackBufferWidth = display_resolutions[index][0];
            presentation.BackBufferHeight = display_resolutions[index][1];
            window_state.viewport_width = presentation.BackBufferWidth;
            window_state.viewport_height = presentation.BackBufferHeight;
        }
    attempt_resolution:
        if (reset == 0) {
            if (create_graphics_device(&presentation)) {
                process_graphics.release_device();
                continue;
            }
        } else {
            const HRESULT result = process_graphics.get_device()->Reset(&presentation);
            if (result != D3D_OK)
                continue;
        }
        {
            HDC dc = GetDC(window_state.window_handle());
            const int refresh_rate = GetDeviceCaps(dc,VREFRESH);
            ReleaseDC(window_state.window_handle(),dc);
            // This first refresh-rate check does nothing; it only places the
            // rate's stack slot ahead of the later check's.
            if (refresh_rate != 60) {
            }
            break;
        }
    }
    if (index >= 16) {
        if (!retried) {
            retried = 1;
            goto retry_resolutions;
        }
        if (reset == 0) {
            report_log_error(&diagnostic_log, "Direct3D \x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94s\x81\x41\x82\xb1\x82\xcc\x89\xf0\x91\x9c\x93x\x82\xc9\x82\xcd\x91\xce\x89\x9e\x82\xb5\x82\xc4\x82\xdc\x82\xb9\x82\xf1\x0d\x0a");
            process_graphics.release_direct3d();
        }
        return -1;
    }
    {
        HDC dc = GetDC(window_state.window_handle());
        const int refresh_rate = GetDeviceCaps(dc,VREFRESH);
        ReleaseDC(window_state.window_handle(),dc);
        if (refresh_rate != 60) {
            window_state.flags.bits.unlimited = 0;
            presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        }
    }
    process_graphics.presentation = presentation;
    const HRESULT result = process_graphics.get_device()->Reset(&presentation);
    if (result != D3D_OK)
        return 0;
    report_log_message(&diagnostic_log, "\x89\xf0\x91\x9c\x93x %d %d\x82\xc5\x8bN\x93\xae\x82\xb5\x82\xdc\x82\xb7\x0d\x0a", presentation.BackBufferWidth,presentation.BackBufferHeight);
    return 0;
}

std::int32_t WindowState::initialize_graphics_device() {
    D3DPRESENT_PARAMETERS presentation;
    D3DDISPLAYMODE mode;
    std::memset(&presentation,0,sizeof(presentation));
    process_graphics.get_direct3d()->GetAdapterDisplayMode(D3DADAPTER_DEFAULT,&mode);
    if (mode.Format == D3DFMT_X8R8G8B8)
        mode.Format = D3DFMT_A8R8G8B8;
    process_graphics.adapter_mode = mode;
    if (process_graphics.windowed() && mode.RefreshRate != 60)
        window_state.flags.bits.unlimited = 0;
    if (window_state.force_disable_vsync)
        process_graphics.disable_vsync = 1;
    if (!process_graphics.windowed()) {
        if (process_graphics.texture_format_mode() == 1) {
            presentation.BackBufferFormat = D3DFMT_R5G6B5;
            process_graphics.configuration.alternate_pixel_format = back_buffer_format::r5g6b5;
        } else if (process_graphics.configuration.alternate_pixel_format == back_buffer_format::unset) {
            presentation.BackBufferFormat = D3DFMT_A8R8G8B8;
            process_graphics.configuration.alternate_pixel_format = back_buffer_format::a8r8g8b8;
            report_log_message(&diagnostic_log, "\x8f\x89\x89\xf1\x8bN\x93\xae\x81\x41\x89\xe6\x96\xca\x82\xf0 32Bits \x82\xc5\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x0d\x0a");
        } else {
            if (!process_graphics.configuration.alternate_pixel_format)
                presentation.BackBufferFormat = D3DFMT_A8R8G8B8;
            else
                presentation.BackBufferFormat = D3DFMT_R5G6B5;
        }
        if (!process_graphics.disable_vsync) {
            if (window_state.flags.bits.unlimited)
                presentation.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
            else if (process_graphics.configuration.presentation_mode == frame_pacing::immediate)
                presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            else
                presentation.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
            presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
        } else {
            presentation.FullScreen_RefreshRateInHz = 0;
            presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
            presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        }
    } else {
        presentation.BackBufferFormat = mode.Format;
        if (mode.Format == D3DFMT_X8R8G8B8)
            presentation.BackBufferFormat = D3DFMT_A8R8G8B8;
        presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
        if (process_graphics.configuration.presentation_mode == frame_pacing::immediate || mode.RefreshRate != 60) {
            presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            window_state.flags.bits.unlimited = 0;
        } else if (window_state.flags.bits.unlimited) {
            presentation.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
        }
        presentation.Windowed = TRUE;
    }
    presentation.EnableAutoDepthStencil = TRUE;
    presentation.AutoDepthStencilFormat = D3DFMT_D16;
    presentation.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    process_graphics.flags.device_initialized = 1;
    process_graphics.graphics_ready = 1;
    process_graphics.presentation = presentation;
    if (configure_graphics_device(0))
        return 1;
    process_graphics.get_device()->GetDeviceCaps(&process_graphics.device_caps);
    if (!(process_graphics.device_caps.TextureOpCaps & D3DTEXOPCAPS_ADD))
        report_log_message(&diagnostic_log, "D3DTEXOPCAPS_ADD \x82\xf0\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41\x90\x46\x89\xc1\x8eZ\x83G\x83~\x83\x85\x83\x8c\x81[\x83g\x83\x82\x81[\x83h\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\x0d\x0a");
    if (process_graphics.device_caps.MaxTextureWidth <= 256)
        report_log_message(&diagnostic_log, "512 \x88\xc8\x8f\xe3\x82\xcc\x83\x65\x83N\x83X\x83`\x83\x83\x82\xf0\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x42\x96w\x82\xc7\x82\xcc\x8aG\x82\xaa\x83{\x83P\x82\xc4\x95\x5c\x8e\xa6\x82\xb3\x82\xea\x82\xdc\x82\xb7\x81\x42\x0d\x0a");
    if (!process_graphics.texture_format_mode()) {
        if (process_graphics.get_direct3d()->CheckDeviceFormat(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,
                presentation.BackBufferFormat,0,D3DRTYPE_TEXTURE,D3DFMT_A8R8G8B8) == D3D_OK)
            process_graphics.flags.argb_textures = 1;
        else {
            process_graphics.flags.argb_textures = 0;
            process_graphics.configuration.flags.force_16bit_textures = 1;
            report_log_message(&diagnostic_log, "D3DFMT_A8R8G8B8 \x82\xf0\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41\x8c\xb8\x90\x46\x83\x82\x81[\x83h\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\x0d\x0a");
        }
    }
    window_state.quit_requested = 0;
    window_frame_initialize();
    process_graphics.render_counter = 0;
    return 0;
}

} // namespace th20
