#include "Graphics.hpp"
#include "WindowState.hpp"
#include "DiagnosticLog.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "SecureCrt.hpp"
#include <gdiplus.h>
#include <cstring>
#include <cwchar>

namespace th20 {

template BITMAPINFO* DiagnosticAllocator::allocate_object<BITMAPINFO>(const char*);
template Gdiplus::ImageCodecInfo* DiagnosticAllocator::allocate_array<Gdiplus::ImageCodecInfo>(const char*, std::int32_t);

std::int32_t find_image_encoder(const wchar_t* mime, CLSID* id) {
    UINT count = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&count, &size);
    if (!size)
        return 0;
    auto* encoders = process_allocator->allocate_array<Gdiplus::ImageCodecInfo>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:483 Gdiplus::ImageCodecInfo", size);
    if (!encoders)
        return 0;
    Gdiplus::GetImageEncoders(count, size, encoders);
    for (UINT i = 0; i < count; ++i) {
        if (std::wcscmp(encoders[i].MimeType, mime) == 0) {
            *id = encoders[i].Clsid;
            TH20_RELEASE_ARRAY_AND_RESET(encoders);
            return 1;
        }
    }
    TH20_RELEASE_ARRAY_AND_RESET(encoders);
    return 0;
}

void save_snapshot_bitmap(HBITMAP bitmap, const char* filename) {
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token;
    Gdiplus::GdiplusStartup(&token, &input, nullptr);
    auto* image = Gdiplus::Bitmap::FromHBITMAP(bitmap, nullptr);
    WCHAR path[MAX_PATH+1];
    std::memset(path, 0, sizeof(path));
    MultiByteToWideChar(932, 0, filename, -1, path, MAX_PATH);
    CLSID encoder;
    if (find_image_encoder(L"image/png", &encoder)) {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(2));
        image->Save(path, &encoder, nullptr);
    }
    delete image;
    Gdiplus::GdiplusShutdown(token);
}

std::int32_t snapshot_worker(void*) {
    BITMAPINFO* info = process_allocator->allocate_object<BITMAPINFO>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:501 BITMAPINFO");
    BITMAPFILEHEADER header{};
    std::memset(&header, 0, sizeof(header));
    header.bfType = 0x4d42;
    header.bfOffBits = 54;
    header.bfSize = header.bfOffBits;
    int row_bytes = window_state.scaled_width * 3;
    header.bfSize += row_bytes * window_state.scaled_height;
    info->bmiHeader.biBitCount = 24;
    info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info->bmiHeader.biWidth = window_state.scaled_width;
    info->bmiHeader.biHeight = window_state.scaled_height;
    info->bmiHeader.biPlanes = 1;
    info->bmiHeader.biCompression = BI_RGB;
    BYTE* pixels = process_graphics.snapshot_pixels;
    HDC dc = GetDC(nullptr);
    RGBTRIPLE* output;
    HBITMAP bitmap = CreateDIBSection(dc, info, DIB_RGB_COLORS, reinterpret_cast<void**>(&output), nullptr, 0);
    pixels = reinterpret_cast<BYTE*>(reinterpret_cast<RGBQUAD*>(pixels) + process_graphics.viewports[2].offset_x)
        + process_graphics.viewports[2].offset_y * process_graphics.snapshot_pitch;
    for (int y = window_state.scaled_height - 1; y > -1; --y) {
        auto* row = reinterpret_cast<RGBQUAD*>(pixels + process_graphics.snapshot_pitch * y);
        for (int x = 0; x < window_state.scaled_width; ++x) {
            output->rgbtRed = row->rgbRed;
            output->rgbtGreen = row->rgbGreen;
            output->rgbtBlue = row->rgbBlue;
            ++row;
            ++output;
        }
    }
    save_snapshot_bitmap(bitmap, process_graphics.snapshot_path);
    DeleteObject(bitmap);
    TH20_RELEASE_BYTES_AND_RESET(info);
    TH20_RELEASE_BYTES_AND_RESET(process_graphics.snapshot_pixels);
    ReleaseDC(nullptr, dc);
    return 0;
}

std::int32_t Graphics::write_snapshot(const char* filename) {
    snapshot_thread.close_and_join();
    IDirect3DSurface9* back_buffer = nullptr;
    ecl_diagnostic_hint("SnapShot! %s\n", filename);
    device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back_buffer);
    if (!back_buffer)
        return -1;
    strcpy_s(snapshot_path, sizeof(snapshot_path), filename);
    switch (presentation.BackBufferFormat) {
    case D3DFMT_R5G6B5: {
        ecl_diagnostic_hint("16bit \x82""\xcd""\x8e""\xe6""\x82""\xe8""\x8d""\x9e""\x82""\xdf""\x82""\xc8""\x82""\xa2""\r\n");
        report_log_message(&diagnostic_log, "16bit \x82""\xcd""\x8e""\xe6""\x82""\xe8""\x8d""\x9e""\x82""\xdf""\x82""\xc8""\x82""\xa2""\r\n");
        goto release_surface;
    }
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8: {
        D3DLOCKED_RECT locked;
        back_buffer->LockRect(&locked, nullptr, 0);
        process_graphics.snapshot_pixels = static_cast<BYTE*>(process_allocator->allocate_bytes(
            locked.Pitch * window_state.viewport_height,
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\mother.cpp:424 BYTE"));
        std::memcpy(process_graphics.snapshot_pixels, locked.pBits, locked.Pitch * window_state.viewport_height);
        process_graphics.snapshot_pitch = locked.Pitch;
        {
            back_buffer->UnlockRect();
        }
        process_graphics.snapshot_thread.start(snapshot_worker, static_cast<void*>(nullptr));
        break;
    }
    default:
        report_log_message(&diagnostic_log, "error : snapShotScreen\n");
        return 1;
    }
release_surface:
    if (back_buffer) {
        back_buffer->Release();
        back_buffer = nullptr;
    }
    return 0;
}

} // namespace th20
