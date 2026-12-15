#include "SystemProtocol.hpp"
#include "LockRegistry.hpp"
#include <cstdio>
#include <mutex>

namespace th20 {
extern const char* xinput_button_names[12];
extern const char* keyboard_key_names[256];
char input_button_label[10];

const char* input_button_name(std::int32_t kind, std::int32_t index) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(15));
    switch (kind) {
    case input_device_kind::xinput:
        if (index < 12)
            return xinput_button_names[index];
        [[fallthrough]];
    case input_device_kind::keyboard:
        if (index < 256)
            return keyboard_key_names[index];
        break;
    }
    sprintf_s(input_button_label, 10, "Button %d", index);
    return input_button_label;
}
}
