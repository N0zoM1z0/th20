#include "SystemProtocol.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "EclDiagnostic.hpp"
#include "StartupDialogResources.hpp"
#include <Windows.h>
#include <cstring>

namespace th20 {

extern InputButtonState* process_input_views[4];
std::uint32_t poll_system_input();
void register_dialog_raw_input(HWND window);

// The configuration uses two different radio-button orders: the first
// maps the selected display mode to the persisted index and scale; the
// second is the contiguous sequence used by controller navigation.
std::int32_t display_mode_buttons[10] = {
    IDC_FULLSCREEN_640, IDC_FULLSCREEN_960, IDC_FULLSCREEN_1280, IDC_WINDOW_640, IDC_WINDOW_960,
    IDC_WINDOW_1280, IDC_WINDOW_1920, IDC_WINDOW_2560, IDC_BORDERLESS_DOT_BY_DOT, IDC_BORDERLESS_MAXIMIZED};
std::int32_t display_mode_scales[10] = {0,1,2,0,1,2,3,4,5,5};
std::int32_t display_navigation_buttons[10] = {
    IDC_BORDERLESS_DOT_BY_DOT, IDC_BORDERLESS_MAXIMIZED, IDC_FULLSCREEN_1280, IDC_FULLSCREEN_960,
    IDC_FULLSCREEN_640, IDC_WINDOW_2560, IDC_WINDOW_1920, IDC_WINDOW_1280, IDC_WINDOW_960, IDC_WINDOW_640};

HWND__* WindowState::dialog_handle() const { return previous_window; }
void WindowState::set_dialog_handle(HWND__* value) { previous_window = value; }

void read_startup_dialog_choices() {
    if (IsDlgButtonChecked(window_state.dialog_handle(), IDC_ASK_EVERY_STARTUP) == BST_CHECKED)
        process_graphics.configuration.flags.show_startup_dialog = 1;
    else
        process_graphics.configuration.flags.show_startup_dialog = 0;
    for (std::int32_t index = 0; index < 10; ++index) {
        if (IsDlgButtonChecked(window_state.dialog_handle(), display_mode_buttons[index]) == BST_CHECKED) {
            process_graphics.configuration.saved_display_mode = index;
            process_graphics.configuration.scale_choice =
                static_cast<std::uint8_t>(display_mode_scales[index]);
            break;
        }
    }
}

INT_PTR CALLBACK startup_dialog_procedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_INITDIALOG:
        if (process_graphics.configuration.flags.show_startup_dialog)
            SendMessageW(GetDlgItem(window,IDC_ASK_EVERY_STARTUP), BM_SETCHECK, BST_CHECKED, 0);
        SendMessageW(GetDlgItem(window,display_mode_buttons[process_graphics.configuration.saved_display_mode]),
                     BM_SETCHECK, BST_CHECKED, 0);
        window_state.flags.bits.startup_dialog_state = startup_dialog_status::open;
        register_dialog_raw_input(window);
        return FALSE;
    case WM_INPUT: {
        UINT size;
        GetRawInputData(reinterpret_cast<HRAWINPUT>(lparam), RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER));
        // The original callback uses array allocation and scalar sized delete.
        BYTE* data = new BYTE[size];
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lparam), RID_INPUT, data, &size, sizeof(RAWINPUTHEADER)) == size) {
            RAWINPUT* input = reinterpret_cast<RAWINPUT*>(data);
            if (input->header.dwType == RIM_TYPEHID) {
                BYTE* report = input->data.hid.bRawData;
                const std::uint32_t report_button_byte = report[1];
                if (report_button_byte) {
                    delete data;
                    goto confirm;
                }
            }
        }
        delete data;
        return FALSE;
    }
    case WM_COMMAND:
        switch (LOWORD(wparam)) {
        case IDC_START_GAME:
        confirm:
            read_startup_dialog_choices();
            window_state.flags.bits.startup_dialog_state = startup_dialog_status::accepted;
            if (IsWindow(window_state.dialog_handle()))
                DestroyWindow(window_state.dialog_handle());
            window_state.set_dialog_handle(nullptr);
            return TRUE;
            break;
        default:
            return FALSE;
        }
    case WM_CLOSE:
        if (window_state.flags.bits.startup_dialog_state == startup_dialog_status::open)
            window_state.flags.bits.startup_dialog_state = startup_dialog_status::cancelled;
        DestroyWindow(window_state.dialog_handle());
        window_state.set_dialog_handle(nullptr);
        break;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
    return TRUE;
}

void show_startup_dialog(HINSTANCE) {
    std::int32_t disabled[10] = {0,0,0,0,0,0,0,0,0,0};
    MSG message;
    if (process_graphics.configuration.flags.show_startup_dialog ||
        (GetKeyState(VK_SHIFT) & 0x80) || (GetKeyState(VK_CONTROL) & 0x80)) {
        std::int32_t selected = 0;
        if (is_japanese_user_locale()) {
            window_state.set_dialog_handle(CreateDialogParamW(window_state.instance_handle(),
                MAKEINTRESOURCEW(IDD_STARTUP_JAPANESE), nullptr, startup_dialog_procedure, 0));
        } else {
            window_state.set_dialog_handle(CreateDialogParamW(window_state.instance_handle(),
                MAKEINTRESOURCEW(IDD_STARTUP_ENGLISH), nullptr, startup_dialog_procedure, 0));
        }

        DEVMODEW mode;
        std::memset(&mode, 0, sizeof(mode));
        mode.dmPelsWidth = 0;
        EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &mode);
        if (mode.dmPelsWidth < 2560 || mode.dmPelsHeight < 1920) {
            disabled[5] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_WINDOW_2560), FALSE);
        }
        if (mode.dmPelsWidth < 1920 && mode.dmPelsHeight < 1440) {
            disabled[6] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_WINDOW_1920), FALSE);
        }
        if (mode.dmPelsWidth < 1280 && mode.dmPelsHeight < 960) {
            disabled[7] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_WINDOW_1280), FALSE);
            disabled[2] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_FULLSCREEN_1280), FALSE);
        }
        if (mode.dmPelsWidth < 960 && mode.dmPelsHeight < 720) {
            disabled[8] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_WINDOW_960), FALSE);
            disabled[3] = 1;
            EnableWindow(GetDlgItem(window_state.dialog_handle(), IDC_FULLSCREEN_960), FALSE);
        }
        for (std::int32_t index = 0; index < 10; ++index) {
            if (IsDlgButtonChecked(window_state.dialog_handle(), display_navigation_buttons[index]) == BST_CHECKED) {
                selected = index;
                break;
            }
        }
        if (!IsWindow(window_state.dialog_handle())) {
            ecl_diagnostic_hint("Invalid window handle.\n");
            return;
        }
        ShowWindow(window_state.dialog_handle(), SW_SHOW);
        while (true) {
            poll_system_input();
            if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (IsDialogMessageW(window_state.dialog_handle(), &message))
                    continue;
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            if (!(((2 & 1) == 1) || !process_input_views[2]) ?
                process_input_views[2]->pressed_bits(input_button::confirm) : 0) {
                read_startup_dialog_choices();
                window_state.flags.bits.startup_dialog_state = startup_dialog_status::accepted;
                DestroyWindow(window_state.dialog_handle());
                window_state.set_dialog_handle(nullptr);
                return;
            }
            if ((!(((2 & 1) == 1) || !process_input_views[2]) ?
                process_input_views[2]->repeated_or_pressed(input_button::down) : 0) && selected < 9) {
                ++selected;
                while (disabled[selected])
                    ++selected;
                CheckRadioButton(window_state.dialog_handle(),IDC_BORDERLESS_DOT_BY_DOT,IDC_WINDOW_640,display_navigation_buttons[selected]);
            }
            if ((!(((2 & 1) == 1) || !process_input_views[2]) ?
                process_input_views[2]->repeated_or_pressed(input_button::up) : 0) && selected > 0) {
                --selected;
                while (disabled[selected])
                    --selected;
                CheckRadioButton(window_state.dialog_handle(),IDC_BORDERLESS_DOT_BY_DOT,IDC_WINDOW_640,display_navigation_buttons[selected]);
            }
            if (!window_state.dialog_handle())
                break;
            Sleep(6);
        }
    }
}

} // namespace th20
