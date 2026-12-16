// InputDevice frame poll (0x00421B00): keyboard, DirectInput and XInput
// reads and the shared input-history update.
#include "SystemProtocol.hpp"
#include "WindowState.hpp"
#include "InputState.hpp"
#include "InputInf.hpp"
#include "Graphics.hpp"
#include "GraphicsApi.hpp"
#include "LockRegistry.hpp"
#include <Xinput.h>
#include <cstring>
#include <mutex>

namespace th20 {
extern InputInf* process_input_inf;
// XInput button masks shared with the input configuration.
extern std::uint32_t xinput_button_masks[20]; // 0x005AE220

std::uint32_t InputDevice::poll() {
    std::uint32_t flags = 0;
    std::uint32_t initial_flags = 0;
    std::memset(raw, 0, sizeof(raw));
    std::lock_guard<std::recursive_mutex> lock(process_locks.slot(15));

    const std::int32_t secondary_view =
        process_input_inf->routing_for_view(1) == logical_index;
    const InputBindings& bindings = *process_input_inf->bindings_for_view(secondary_view);

    switch (kind) {
    case input_device_kind::keyboard: {
        if (window_state.active != 0) {
            GetKeyboardState(raw);
            if (initial_flags != flags)
                process_input_inf->set_last_input_kind(kind);
            switch (kind) {
            case input_device_kind::keyboard: {
                flags |= (raw[bindings.keyboard.slot4] & 0x80) ? input_button::up : 0;
                flags |= (raw[bindings.keyboard.slot5] & 0x80) ? input_button::down : 0;
                flags |= (raw[bindings.keyboard.slot6] & 0x80) ? input_button::left : 0;
                flags |= (raw[bindings.keyboard.slot7] & 0x80) ? input_button::right : 0;
                flags |= (raw[bindings.keyboard.slot0] & 0x80) ? input_button::shot : 0;
                flags |= (raw[bindings.keyboard.slot1] & 0x80) ? input_button::bomb : 0;
                flags |= (raw[bindings.keyboard.slot2] & 0x80) ? input_button::focus : 0;
                flags |= (raw[bindings.keyboard.slot3] & 0x80) ? input_button::pause : 0;
                flags |= (raw[VK_RETURN] & 0x80) ? input_button::enter : 0;
                flags |= (raw[VK_HOME] & 0x80) ? input_button::snapshot : 0;
                flags |= (raw['P'] & 0x80) ? input_button::snapshot : 0;
                flags |= (raw[VK_END] & 0x80) ? input_button::retry_shortcut : 0;
                flags |= (raw['R'] & 0x80) ? input_button::retry_shortcut : 0;
                flags |= (raw[VK_NUMPAD8] & 0x80) ? input_button::up : 0;
                flags |= (raw[VK_NUMPAD2] & 0x80) ? input_button::down : 0;
                flags |= (raw[VK_NUMPAD4] & 0x80) ? input_button::left : 0;
                flags |= (raw[VK_NUMPAD6] & 0x80) ? input_button::right : 0;
                flags |= (raw[VK_NUMPAD7] & 0x80) ? (input_button::up | input_button::left) : 0;
                flags |= (raw[VK_NUMPAD9] & 0x80) ? (input_button::up | input_button::right) : 0;
                flags |= (raw[VK_NUMPAD1] & 0x80) ? (input_button::down | input_button::left) : 0;
                flags |= (raw[VK_NUMPAD3] & 0x80) ? (input_button::down | input_button::right) : 0;
            } break;
            }
        }
    } break;
    case input_device_kind::xinput: {
        XINPUT_STATE state;
        std::memset(&state, 0, sizeof(state));
        const DWORD xinput_status = XInputGetState(xinput_index, &state);
        if (xinput_status == ERROR_SUCCESS) {
            std::uint32_t pad_bits = state.Gamepad.wButtons;
            if (state.Gamepad.bLeftTrigger >= 0x1E) pad_bits |= xinput_pad::left_trigger;
            if (state.Gamepad.bRightTrigger >= 0x1E) pad_bits |= xinput_pad::right_trigger;
            if (state.Gamepad.sThumbLY >= 0x1EA9) pad_bits |= xinput_pad::up;
            if (state.Gamepad.sThumbLY <= -0x1EA9) pad_bits |= xinput_pad::down;
            if (state.Gamepad.sThumbLX >= 0x1EA9) pad_bits |= xinput_pad::right;
            if (state.Gamepad.sThumbLX <= -0x1EA9) pad_bits |= xinput_pad::left;

            if (pad_bits & xinput_pad::up) flags |= input_button::up;
            if (pad_bits & xinput_pad::down) flags |= input_button::down;
            if (pad_bits & xinput_pad::left) flags |= input_button::left;
            if (pad_bits & xinput_pad::right) flags |= input_button::right;
            if (pad_bits & xinput_button_masks[bindings.alternate_pad.slot0]) flags |= input_button::shot;
            if (pad_bits & xinput_button_masks[bindings.alternate_pad.slot1]) flags |= input_button::bomb;
            if (pad_bits & xinput_button_masks[bindings.alternate_pad.slot2]) flags |= input_button::focus;
            if (pad_bits & xinput_button_masks[bindings.alternate_pad.slot3]) flags |= input_button::pause;

            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_A) raw[0] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_B) raw[1] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_X) raw[2] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_Y) raw[3] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) raw[8] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) raw[9] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) raw[4] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) raw[5] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_START) raw[10] = 0x80;
            if (state.Gamepad.wButtons & XINPUT_GAMEPAD_BACK) raw[11] = 0x80;
            if (state.Gamepad.bLeftTrigger >= 0x1E) raw[6] = 0x80;
            if (state.Gamepad.bRightTrigger >= 0x1E) raw[7] = 0x80;
            if (initial_flags != flags)
                process_input_inf->set_last_input_kind(kind);
        }
    } break;
    case input_device_kind::direct_input: {
        // A Poll or GetDeviceState failure exits without committing a new
        // button history.
        initial_flags = flags;
        HRESULT status = direct_input->Poll();
        if (FAILED(status)) {
            std::int32_t attempts = 0;
            status = direct_input->Acquire();
        retry_input_lost:
            if (status == DIERR_INPUTLOST) {
                status = direct_input->Acquire();
                ++attempts;
                if (attempts >= 400) return flags;
                goto retry_input_lost;
            }
            return flags;
        }

        DIJOYSTATE2 joystick;
        std::memset(&joystick, 0, sizeof(joystick));
        status = direct_input->GetDeviceState(sizeof(joystick), &joystick);
        if (FAILED(status))
            return flags;

        map_input_byte(&flags, bindings.pad.slot0, input_button::shot, joystick.rgbButtons);
        map_input_byte(&flags, bindings.pad.slot1, input_button::bomb, joystick.rgbButtons);
        map_input_byte(&flags, bindings.pad.slot3, input_button::pause, joystick.rgbButtons);
        map_input_byte(&flags, bindings.pad.slot2, input_button::focus, joystick.rgbButtons);

        flags |= joystick.lX > static_cast<std::int16_t>(process_graphics.configuration.pad_axis_threshold_x) ? input_button::right : 0;
        flags |= joystick.lX < -static_cast<std::int16_t>(process_graphics.configuration.pad_axis_threshold_x) ? input_button::left : 0;
        flags |= joystick.lY > static_cast<std::int16_t>(process_graphics.configuration.pad_axis_threshold_y) ? input_button::down : 0;
        flags |= joystick.lY < -static_cast<std::int16_t>(process_graphics.configuration.pad_axis_threshold_y) ? input_button::up : 0;
        for (std::int32_t i = 0; i < 32; ++i) {
            if (joystick.rgbButtons[i] != 0)
                raw[i] = 0x80;
        }
        if (initial_flags != flags)
            process_input_inf->set_last_input_kind(kind);
    } break;
    }

    buttons.previous = buttons.current;
    buttons.current = flags;
    buttons.update();
    return flags;
}
} // namespace th20
