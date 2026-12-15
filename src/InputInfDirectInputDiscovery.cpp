// Complete original 726B InputInf DirectInput device creation pipeline.
#include "InputInf.hpp"
#include "WindowState.hpp"
#include "GraphicsApi.hpp"
#include "DiagnosticLog.hpp"
#include "Graphics.hpp"
namespace th20 {
extern InputInf* process_input_inf;
extern const char original_directinput_create_error[];
extern const char original_keyboard_create_error[];
extern const char original_keyboard_format_error[];
extern const char original_keyboard_cooperative_error[];
extern const char original_directinput_started[];
extern IDirectInputDevice8W* most_recent_pad_device;
BOOL CALLBACK original_directinput_enumerate_devices(const DIDEVICEINSTANCEW*, void*);
BOOL CALLBACK original_directinput_pad_object_callback(const DIDEVICEOBJECTINSTANCEW*, void*);
std::int32_t InputInf::discover_directinput_devices() {
    HINSTANCE instance = window_state.instance_handle();
    HRESULT status = DirectInput8Create(instance,
        0x800, IID_IDirectInput8W,
        reinterpret_cast<void**>(direct_input_handle_slot()), nullptr);
    if (FAILED(status)) {
        set_direct_input_handle(nullptr);
        report_log_message(&diagnostic_log, original_directinput_create_error);
        return -1;
    }
    IDirectInput8W* dinput = direct_input_handle();
    if (FAILED(dinput->CreateDevice(GUID_SysKeyboard, &keyboard_input_device, nullptr))) {
        release_direct_input();
        report_log_message(&diagnostic_log, original_keyboard_create_error);
        return -1;
    }
    if (FAILED(keyboard_input_device->SetDataFormat(&c_dfDIKeyboard))) {
        if (keyboard_input_device != nullptr) {
            keyboard_input_device->Release();
            keyboard_input_device = nullptr;
        }
        release_direct_input();
        report_log_message(&diagnostic_log, original_keyboard_format_error);
        return -1;
    }
    status = keyboard_input_device->SetCooperativeLevel(
        window_state.window_handle(),
        DISCL_FOREGROUND | DISCL_NONEXCLUSIVE | DISCL_NOWINKEY);
    if (FAILED(status)) {
        if (keyboard_input_device != nullptr) {
            keyboard_input_device->Release();
            keyboard_input_device = nullptr;
        }
        release_direct_input();
        report_log_message(&diagnostic_log, original_keyboard_cooperative_error);
        return -1;
    }
    keyboard_input_device->Acquire();
    report_log_message(&diagnostic_log, original_directinput_started);
    direct_input_handle()->EnumDevices(DI8DEVCLASS_GAMECTRL,
       original_directinput_enumerate_devices, nullptr, DIEDFL_ATTACHEDONLY);
    for (std::int32_t i=0; i<4; ++i) {
        if (pad_devices[i] != nullptr) {
            most_recent_pad_device = pad_devices[i];
            pad_devices[i]->EnumObjects(original_directinput_pad_object_callback, nullptr, DIDFT_ALL);
            devices[num_devices].initialize_directinput(i, num_devices);
            ++num_devices;
        }
    }
    return 0;
}
} // namespace th20
