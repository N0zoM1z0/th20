#include "InputInf.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include <Xinput.h>
#include <cstring>
#include "LockRegistry.hpp"
#include "EclDiagnostic.hpp"
#include <mutex>
namespace th20 {
// Entire original 465-byte signed device/route initialization boss.
// First tear down the old devices, hold real lock slot 15, initialize
// keyboard, discover DirectInput and XInput, and update persistent
// Graphics configuration through its actual two-DWORD route array.
std::int32_t InputInf::initialize_devices() {
    shutdown();
    std::lock_guard<std::recursive_mutex> lock(process_locks.slot(15));
    num_devices = 0;
    devices[num_devices].initialize_keyboard(num_devices);
    ++num_devices;
    discover_directinput_devices();
    discover_xinput_devices();
    ecl_diagnostic_hint("Pad Num : %d\n", num_devices);
    view_devices[0] = process_graphics.configuration.saved_view_devices.values[0];
    view_devices[1] = -1;
    if (view_devices[0] >= num_devices)
        view_devices[0] = 0;
    if (view_devices[0] < 1) {
        if (view_devices[1] == 1) {
            if (num_devices > 2)
                view_devices[0] = 2;
        } else if (num_devices > 1) {
            view_devices[0] = 1;
        }
    }
    process_graphics.configuration.saved_view_devices.values[0] = view_devices[0];
    return 0;
}

// Complete original 170-byte XInput device discovery. The native
// local result of XInputGetState is retained before comparing with
// ERROR_SUCCESS, as observed in the original machine code.
std::int32_t InputInf::discover_xinput_devices() {
    std::int32_t found = 0;
    for (std::int32_t i = 0; i < 4; ++i) {
        XINPUT_STATE gamepad;
        std::memset(&gamepad, 0, sizeof(gamepad));
        const DWORD result = XInputGetState(i, &gamepad);
        if (result == ERROR_SUCCESS) {
            devices[num_devices].initialize_xinput(i, num_devices);
            ++num_devices;
            ++found;
        }
    }
    return found;
}
}
