#include "InputInf.hpp"
#include "GraphicsApi.hpp"
#include "EclDiagnostic.hpp"
#include "LockRegistry.hpp"
#include <mutex>

namespace th20 {

// Releases the DirectInput interface at +0x1C, clearing it afterwards.
void InputInf::release_direct_input() {
    if (direct_input != nullptr) {
        direct_input->Release();
        direct_input = nullptr;
    }
}
// Shuts down the 12 input devices and four DirectInput pads under lock
// slot 15, unacquiring and releasing each device.
std::int32_t InputInf::shutdown() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(15));
    num_devices = 0;
    for (std::int32_t i = 0; i < 12; ++i)
        devices[i].reset_header();
    if (keyboard_input_device != nullptr) {
        ecl_diagnostic_hint("DirectInput Release\n");
        keyboard_input_device->Unacquire();
        if (keyboard_input_device != nullptr) {
            keyboard_input_device->Release();
            keyboard_input_device = nullptr;
        }
    }
    for (std::int32_t i = 0; i < 4; ++i) {
        if (pad_devices[i] != nullptr) {
            ecl_diagnostic_hint("DirectInput(Pad) Release\n");
            pad_devices[i]->Unacquire();
            if (pad_devices[i] != nullptr) {
                pad_devices[i]->Release();
                pad_devices[i] = nullptr;
            }
        }
    }
    ecl_diagnostic_hint("DirectInput Device Release\n");
    release_direct_input();
    return 0;
}
} // namespace th20
