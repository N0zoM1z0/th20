#include "InputInf.hpp"
#include "GraphicsApi.hpp"
#include <Wbemidl.h>
#include <OleAuto.h>
#include <cwchar>

namespace th20 {
extern InputInf* process_input_inf;
IDirectInputDevice8W* most_recent_pad_device = nullptr;

BOOL is_xinput_device(const GUID* product) {
    IWbemLocator* locator = nullptr;
    IEnumWbemClassObject* enumerator = nullptr;
    IWbemClassObject* devices[20] = {nullptr};
    IWbemServices* services = nullptr;
    BSTR namespace_name = nullptr;
    BSTR device_id = nullptr;
    BSTR class_name = nullptr;
    ULONG returned = 0;
    bool found = false;
    UINT index = 0;
    VARIANT value;
    VariantInit(&value);
    HRESULT status = CoInitialize(nullptr);
    bool uninitialize = SUCCEEDED(status) ? true : false;

    status = CoCreateInstance(CLSID_WbemLocator, nullptr, CLSCTX_INPROC_SERVER,
                              IID_IWbemLocator, reinterpret_cast<void**>(&locator));
    if (FAILED(status) || !locator) {
        goto cleanup;
    }

    namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
    if (!namespace_name) {
        goto cleanup;
    }
    class_name = SysAllocString(L"Win32_PNPEntity");
    if (!class_name) {
        goto cleanup;
    }
    device_id = SysAllocString(L"DeviceID");
    if (!device_id) {
        goto cleanup;
    }

    status = locator->ConnectServer(namespace_name, nullptr, nullptr, nullptr,
                                    0, nullptr, nullptr, &services);
    if (FAILED(status) || !services) {
        goto cleanup;
    }
    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr,
                      RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                      nullptr, EOAC_NONE);
    status = services->CreateInstanceEnum(class_name, 0, nullptr, &enumerator);
    if (FAILED(status) || !enumerator) {
        goto cleanup;
    }

    for (;;) {
        status = enumerator->Next(10000, 20, devices, &returned);
        if (FAILED(status)) {
            goto cleanup;
        }
        if (returned == 0)
            break;
        for (index = 0; index < returned; ++index) {
            if (devices[index]) {
                status = devices[index]->Get(device_id, 0, &value, nullptr, nullptr);
            } else {
                continue;
            }
            if (SUCCEEDED(status) && value.vt == VT_BSTR && value.bstrVal &&
                wcsstr(value.bstrVal, L"IG_")) {
                DWORD pid = 0, vid = 0;
                WCHAR* vendor = wcsstr(value.bstrVal, L"VID_");
                if (vendor && swscanf_s(vendor, L"VID_%4X", &vid) != 1)
                    vid = 0;
                WCHAR* product_id = wcsstr(value.bstrVal, L"PID_");
                if (product_id && swscanf_s(product_id, L"PID_%4X", &pid) != 1)
                    pid = 0;
                DWORD id = MAKELONG(vid, pid);
                if (id == product->Data1) {
                    found = true;
                    goto cleanup;
                }
            }
            if (devices[index]) {
                devices[index]->Release();
                devices[index] = nullptr;
            }
        }
    }

cleanup:
    if (namespace_name) {
        SysFreeString(namespace_name);
    }
    if (device_id) {
        SysFreeString(device_id);
    }
    if (class_name) {
        SysFreeString(class_name);
    }
    for (index = 0; index < 20; ++index) {
        if (devices[index]) {
            devices[index]->Release();
            devices[index] = nullptr;
        }
    }
    if (enumerator) {
        enumerator->Release();
        enumerator = nullptr;
    }
    if (locator) {
        locator->Release();
        locator = nullptr;
    }
    if (services) {
        services->Release();
        services = nullptr;
    }
    if (uninitialize) {
        CoUninitialize();
    }
    return found;
}

BOOL CALLBACK original_directinput_enumerate_devices(const DIDEVICEINSTANCEW* device, void*) {
    if (is_xinput_device(&device->guidProduct))
        return DIENUM_CONTINUE;
    for (std::int32_t index = 0; index < 4; ++index) {
        if (!process_input_inf->pad_device(index)) {
            IDirectInput8W* direct_input = process_input_inf->direct_input_handle();
            HRESULT status = direct_input->CreateDevice(
                device->guidInstance, process_input_inf->pad_device_slot(index), nullptr);
            return DIENUM_CONTINUE;
        }
    }
    return DIENUM_STOP;
}

BOOL CALLBACK original_directinput_pad_object_callback(const DIDEVICEOBJECTINSTANCEW* object, void*) {
    DIPROPRANGE range = {};
    if (object->dwType & DIDFT_AXIS) {
        range.diph.dwSize = sizeof(range);
        range.diph.dwHeaderSize = sizeof(range.diph);
        range.diph.dwHow = DIPH_BYID;
        range.diph.dwObj = object->dwType;
        range.lMin = -1000;
        range.lMax = 1000;
        IDirectInputDevice8W* current_device = most_recent_pad_device;
        if (FAILED(current_device->SetProperty(DIPROP_RANGE, &range.diph)))
            return DIENUM_STOP;
    }
    return DIENUM_CONTINUE;
}

void clear_keyboard_toggles() {
    BYTE keys[256];
    GetKeyboardState(keys);
    for (std::int32_t index = 0; index < 256; ++index)
        keys[index] &= 0x7f;
    SetKeyboardState(keys);
}

} // namespace th20
