#include "InputState.hpp"
#include "Graphics.hpp"
#include <Windows.h>
#include <mmsystem.h>
#include <Xinput.h>
#include <cstring>

namespace th20 {
extern InputButtonState process_button_states[4];
JOYCAPSW joystick_caps[2]{};
// The native file-backed mask region ends at the independently referenced
// keyboard-code table. Only the first twelve slots name supported buttons.
std::uint32_t xinput_button_masks[20] = {
    XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B, XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y,
    XINPUT_GAMEPAD_LEFT_SHOULDER, XINPUT_GAMEPAD_RIGHT_SHOULDER,
    0x10000u, 0x20000u, XINPUT_GAMEPAD_LEFT_THUMB, XINPUT_GAMEPAD_RIGHT_THUMB,
    XINPUT_GAMEPAD_START, XINPUT_GAMEPAD_BACK
};

std::uint32_t map_input_mask(std::uint32_t* output, std::int16_t index,
                             std::uint32_t bit, std::uint32_t input) {
    if (index < 0) return 0;
    const std::uint32_t flag = 1u << index;
    *output |= (input & flag) ? bit : 0;
    return (input & flag) ? bit : 0;
}

std::uint32_t poll_legacy_joystick(std::int32_t index) {
    std::uint32_t flags = 0;
    InputButtonState* buttons = &process_button_states[index];
    JOYINFOEX state;
    std::memset(&state, 0, sizeof(state));
    state.dwSize = sizeof(state);
    state.dwFlags = JOY_RETURNALL;
    if (joyGetPosEx(index == 0 ? JOYSTICKID1 : JOYSTICKID2, &state) != JOYERR_NOERROR)
        return flags;

    map_input_mask(&flags, 0, 1, state.dwButtons);
    map_input_mask(&flags, 1, 1, state.dwButtons);
    map_input_mask(&flags, 2, 1, state.dwButtons);
    map_input_mask(&flags, 3, 1, state.dwButtons);
    DWORD deadzone = (joystick_caps[index].wXmax - joystick_caps[index].wXmin) / 2 / 2;
    flags |= (state.dwXpos > (joystick_caps[index].wXmin + joystick_caps[index].wXmax) / 2 + deadzone) ? 0x80u : 0u;
    flags |= (state.dwXpos < (joystick_caps[index].wXmin + joystick_caps[index].wXmax) / 2 - deadzone) ? 0x40u : 0u;
    deadzone = (joystick_caps[index].wYmax - joystick_caps[index].wYmin) / 2 / 2;
    flags |= (state.dwYpos > (joystick_caps[index].wYmin + joystick_caps[index].wYmax) / 2 + deadzone) ? 0x20u : 0u;
    flags |= (state.dwYpos < (joystick_caps[index].wYmin + joystick_caps[index].wYmax) / 2 - deadzone) ? 0x10u : 0u;
    buttons->previous = buttons->current;
    buttons->current = flags;
    buttons->update();
    return flags;
}

std::uint32_t poll_system_input() {
    process_button_states[2].previous = process_button_states[2].current;
    poll_legacy_joystick(0);
    poll_legacy_joystick(1);
    std::uint32_t flags = 0;
    for (std::int32_t index = 0; index < 4; ++index) {
        XINPUT_STATE state;
        const DWORD status = XInputGetState(index, &state);
        if (status == ERROR_SUCCESS) {
            std::uint32_t pad_bits = state.Gamepad.wButtons;
            if (state.Gamepad.bLeftTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD) pad_bits |= 0x10000;
            if (state.Gamepad.bRightTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD) pad_bits |= 0x20000;
            if (state.Gamepad.sThumbLY >= XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) pad_bits |= 1;
            if (state.Gamepad.sThumbLY <= -XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) pad_bits |= 2;
            if (state.Gamepad.sThumbLX >= XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) pad_bits |= 8;
            if (state.Gamepad.sThumbLX <= -XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) pad_bits |= 4;

            if (pad_bits & 1) flags |= 0x10;
            if (pad_bits & 2) flags |= 0x20;
            if (pad_bits & 4) flags |= 0x40;
            if (pad_bits & 8) flags |= 0x80;
            if ((pad_bits & XINPUT_GAMEPAD_A) || (pad_bits & XINPUT_GAMEPAD_B) ||
                (pad_bits & XINPUT_GAMEPAD_X) || (pad_bits & XINPUT_GAMEPAD_Y))
                flags |= 1;
        }
    }
    process_button_states[2].current =
        process_button_states[0].current | process_button_states[1].current | flags;
    process_button_states[2].update();
    return process_button_states[2].current;
}

std::int32_t initialize_legacy_joysticks() {
    JOYINFOEX state;
    std::memset(&state, 0, sizeof(state));
    state.dwSize = sizeof(state);
    state.dwFlags = JOY_RETURNALL;
    if (joyGetPosEx(JOYSTICKID1, &state) != JOYERR_NOERROR &&
        joyGetPosEx(JOYSTICKID2, &state) != JOYERR_NOERROR) {
        process_graphics.flags.legacy_joystick_present = 0;
        return 1;
    }
    joyGetDevCapsW(JOYSTICKID1, &joystick_caps[0], sizeof(JOYCAPSW));
    joyGetDevCapsW(JOYSTICKID2, &joystick_caps[1], sizeof(JOYCAPSW));
    process_graphics.flags.legacy_joystick_present = 1;
    return 0;
}

} // namespace th20
