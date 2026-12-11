#include <Windows.h>

namespace th20 {

void register_dialog_raw_input(HWND window) {
    RAWINPUTDEVICE device;
    device.usUsagePage = 1;
    device.usUsage = 4;
    device.dwFlags = RIDEV_INPUTSINK;
    device.hwndTarget = window;
    RegisterRawInputDevices(&device, 1, sizeof(device));
}

} // namespace th20
