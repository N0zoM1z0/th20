#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "WindowState.hpp"

extern "C" BOOL WINAPI WINNLSEnableIME(HWND, BOOL);

namespace th20 {

void bring_window_to_foreground(HWND__* window) {
    SetForegroundWindow(window);
}

void WindowState::restore_system_settings() {
    SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE, window_state.saved_screen_saver, nullptr, SPIF_SENDCHANGE);
    SystemParametersInfoW(SPI_SETLOWPOWERACTIVE, window_state.saved_low_power, nullptr, SPIF_SENDCHANGE);
    SystemParametersInfoW(SPI_SETPOWEROFFACTIVE, window_state.saved_power_off, nullptr, SPIF_SENDCHANGE);
    WINNLSEnableIME(nullptr, TRUE);
}

int is_japanese_user_locale() {
    const LCID locale = GetUserDefaultLCID();
    return locale == MAKELCID(MAKELANGID(LANG_JAPANESE, SUBLANG_JAPANESE_JAPAN), SORT_DEFAULT) ? 1 : 0;
}

} // namespace th20
