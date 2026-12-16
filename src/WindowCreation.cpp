#define UNICODE
#define _UNICODE
#include "SystemProtocol.hpp"
#include <Windows.h>
#include <cstring>

#include "Graphics.hpp"
#include "WindowState.hpp"

namespace th20 {

LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

// The physical 0x004117A0 body folds with identical setters credited elsewhere.
void WindowState::set_window(HWND__* value) { window = value; }

// Registers the "BASE" class, restores the saved display mode and frame
// pacing, computes the layout and creates either a fullscreen popup, a
// desktop-sized popup (modes 8 and 9) or a framed window at the saved
// position. Returns nonzero when no window was created.
std::int32_t WindowState::create_window(HINSTANCE__* instance) {
    const wchar_t* title = is_japanese_user_locale()
        ? L"\u6771\u65B9\u9326\u4E0A\u4EAC\u3000\uFF5E Fossilized Wonder. ver 1.00c"
        : L"TH20 - Fossilized Wonder. ver 1.00c";
    WNDCLASSW window_class;
    std::memset(&window_class, 0, sizeof(window_class));
    window_class.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.hInstance = instance;
    window_class.lpfnWndProc = window_procedure;
    active = 1;
    cursor_latch = 0;
    window_class.lpszClassName = L"BASE";
    RegisterClassW(&window_class);
    set_display_mode(process_graphics.configuration.saved_display_mode);
    process_graphics.presentation.Windowed = display_mode() >= display_mode::windowed_small ? 1 : 0;
    if (process_graphics.configuration.frame_skip == 0 &&
        process_graphics.configuration.presentation_mode == frame_pacing::vertical_sync) {
        flags.bits.unlimited = 1;
    } else {
        flags.bits.unlimited = 0;
    }
    present_sleep[0].reset(15);
    present_sleep[1].reset(12);
    present_sleep[2].reset(12);
    present_sleep[3].reset(8);
    present_sleep_profile = 0;
    compute_layout(1);
    if (process_graphics.windowed() == 0) {
        const std::int32_t width = client_width;
        const std::int32_t height = client_height;
        set_window(CreateWindowExW(0, L"BASE", title, WS_POPUP | WS_VISIBLE, 0, 0, width, height,
                                   nullptr, nullptr, instance, nullptr));
    } else if (window_state.display_mode() != display_mode::desktop_snapped && window_state.display_mode() != display_mode::desktop_stretched) {
        RECT rect = {0, 0, client_width, client_height};
        const DWORD style = WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
        AdjustWindowRectEx(&rect, style, FALSE, 0);
        window = CreateWindowExW(0, L"BASE", title, style,
                                 process_graphics.configuration.saved_window_x,
                                 process_graphics.configuration.saved_window_y,
                                 rect.right - rect.left, rect.bottom - rect.top,
                                 nullptr, nullptr, instance, nullptr);
        ShowWindow(window, SW_SHOW);
        InvalidateRect(window, nullptr, TRUE);
        UpdateWindow(window);
    } else {
        const DWORD style = WS_POPUP;
        window = CreateWindowExW(WS_EX_APPWINDOW, L"BASE", title, style, 0, 0, client_width,
                                 client_height, nullptr, nullptr, instance, nullptr);
        SetWindowLongW(window, GWL_STYLE, 0);
        ShowWindow(window, SW_SHOW);
        InvalidateRect(window, nullptr, TRUE);
        UpdateWindow(window);
    }
    GetWindowRect(window, &process_graphics.window_rectangle);
    process_graphics.window_handle = window;
    if (window == nullptr) {
        return 1;
    }
    return 0;
}

// Alt+Enter cycles fullscreen and windowed modes; maximizing a framed
// window switches it to the matching fullscreen size. Menu activation
// through the keyboard or mouse is swallowed.
LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        if (!window_state.flags.bits.background_painted) {
            PAINTSTRUCT paint;
            HDC context = BeginPaint(window, &paint);
            HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(context, &paint.rcPaint, brush);
            DeleteObject(brush);
            EndPaint(window, &paint);
            window_state.flags.bits.background_painted = 1;
        }
        break;
        break;
    case WM_ACTIVATEAPP:
        window_state.active = wparam != 0;
        if (window_state.active) {
            window_state.cursor_latch = 0;
            SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
        } else {
            window_state.cursor_latch = 1;
            SetWindowPos(window, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
        }
        break;
    case WM_DISPLAYCHANGE:
        if (process_graphics.windowed() == 0) {
            Sleep(3000);
        }
        window_state.startup_status = 300;
        break;
        break;
    case WM_SYSCOMMAND:
        switch (wparam & 0xFFF0) {
        case SC_KEYMENU:
            return 1;
        case SC_MOUSEMENU:
            return 1;
        }
        break;
    case WM_SIZE:
        if (window_state.flags.bits.started) {
            switch (wparam) {
                break;
            case SIZE_MAXIMIZED:
                window_state.set_device_reset(1);
                switch (window_state.display_mode()) {
                case display_mode::windowed_small:
                    window_state.set_display_mode(display_mode::fullscreen_small);
                    break;
                case display_mode::windowed_medium:
                    window_state.set_display_mode(display_mode::fullscreen_medium);
                    break;
                case display_mode::windowed_large:
                default:
                    window_state.set_display_mode(display_mode::fullscreen_large);
                    break;
                case display_mode::windowed_extra_large:
                    window_state.set_display_mode(display_mode::fullscreen_large);
                    break;
                }
                break;
            }
        }
        break;
    case WM_SYSKEYDOWN:
        switch (wparam) {
        case VK_RETURN:
            window_state.set_device_reset(1);
            switch (window_state.display_mode()) {
            case display_mode::windowed_small:
                window_state.set_display_mode(display_mode::fullscreen_small);
                break;
            case display_mode::windowed_medium:
                window_state.set_display_mode(display_mode::fullscreen_medium);
                break;
            case display_mode::windowed_large:
                window_state.set_display_mode(display_mode::fullscreen_large);
                break;
            case display_mode::windowed_extra_large:
                window_state.set_display_mode(display_mode::fullscreen_large);
                break;
            case display_mode::windowed_huge:
                window_state.set_display_mode(display_mode::fullscreen_large);
                break;
            case display_mode::fullscreen_small:
                window_state.set_display_mode(display_mode::windowed_small);
                break;
            case display_mode::fullscreen_medium:
                window_state.set_display_mode(display_mode::windowed_medium);
                break;
            case display_mode::fullscreen_large:
                if (process_graphics.configuration.scale_choice == scale_choice::huge) {
                    window_state.set_display_mode(display_mode::windowed_huge);
                } else if (process_graphics.configuration.scale_choice == scale_choice::extra_large) {
                    window_state.set_display_mode(display_mode::windowed_extra_large);
                } else {
                    window_state.set_display_mode(display_mode::windowed_large);
                }
                break;
            case display_mode::desktop_snapped:
            case display_mode::desktop_stretched:
                switch (process_graphics.configuration.scale_choice) {
                case scale_choice::standard:
                    window_state.set_display_mode(display_mode::windowed_small);
                    break;
                case scale_choice::medium:
                    window_state.set_display_mode(display_mode::windowed_medium);
                    break;
                case scale_choice::large:
                    window_state.set_display_mode(display_mode::windowed_large);
                    break;
                case scale_choice::extra_large:
                    window_state.set_display_mode(display_mode::windowed_extra_large);
                    break;
                case scale_choice::huge:
                    window_state.set_display_mode(display_mode::windowed_huge);
                    break;
                case scale_choice::desktop:
                    window_state.set_display_mode(display_mode::windowed_large);
                    break;
                }
                break;
            }
            break;
        }
        break;
    case WM_SETCURSOR:
        if (process_graphics.windowed() == 0 || window_state.display_mode() == display_mode::desktop_snapped ||
            window_state.display_mode() == display_mode::desktop_stretched) {
            if (window_state.cursor_latch) {
                SetCursor(LoadCursorW(nullptr, IDC_ARROW));
                do {
                } while (ShowCursor(TRUE) < 0);
            } else {
                do {
                } while (ShowCursor(FALSE) >= 0);
                SetCursor(nullptr);
            }
        } else {
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            ShowCursor(TRUE);
        }
        return 1;
    case WM_CLOSE:
        process_graphics.flags.shutdown_request = 1;
        return 1;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

} // namespace th20
