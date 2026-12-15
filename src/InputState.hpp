#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
struct IDirectInputDevice8W;
namespace th20 {

// Button state and input history, copied each frame by the input owner.
struct InputButtonState {
    InputButtonState();
    std::uint32_t current, previous, repeat8, repeat12, pressed, released;
    std::array<std::uint32_t, 32> repeat8_count, repeat12_count;
    std::array<std::uint32_t, 32> replay_repeat8_count, held_frames, replay_held_frames;
    std::uint32_t unread_replay_word, replay_current, replay_previous, replay_repeat;
    std::uint32_t replay_pressed, replay_released;
    std::uint32_t held8, replay_held8, last_input_kind, suppress_previous;
    void update();
    void reset_replay();
    void update_replay();
    std::uint32_t current_bits(std::uint32_t mask) const;
    // Masked replay input bits (+0x29C).
    std::uint32_t replay_current_bits(std::uint32_t mask) const;
    std::uint32_t replay_pressed_bits(std::uint32_t mask) const;
    // Physical button index must be in 0..31; the receiver must be valid.
    std::uint32_t held_frame_count(std::uint32_t index) const;
    std::uint32_t replay_held_frame_count(std::uint32_t index) const;
    std::uint32_t pressed_bits(std::uint32_t mask) const;
    int repeated_or_pressed(std::uint32_t mask) const;
};
static_assert(sizeof(InputButtonState) == 0x2c0);
static_assert(offsetof(InputButtonState, held_frames) == 0x198);
static_assert(offsetof(InputButtonState, held8) == 0x2b0);
static_assert(offsetof(InputButtonState, replay_current) == 0x29c);

struct InputDevice {
    InputDevice();
    std::int32_t kind, logical_index;
    IDirectInputDevice8W* direct_input;
    std::int32_t xinput_index;
    InputButtonState buttons;
    // 256-byte keyboard/pad state buffer.
    std::uint8_t raw[256];
    std::uint32_t unread_word_after_raw;
    void reset_header();
    void initialize_keyboard(std::int32_t index);
    void initialize_xinput(std::int32_t physical, std::int32_t logical);
    std::uint32_t poll();
    InputButtonState* button_state();
    std::uint8_t* raw_buttons();
    std::int32_t is_keyboard();
    std::int32_t is_directinput();
    std::int32_t is_xinput();
    // Registers a DirectInput pad.
    void initialize_directinput(std::int32_t physical, std::int32_t logical);
};
static_assert(sizeof(void*) != 4 || sizeof(InputDevice) == 0x3d4);
static_assert(sizeof(void*) != 4 || offsetof(InputDevice, buttons) == 0x10);
static_assert(sizeof(void*) != 4 || offsetof(InputDevice, raw) == 0x2d0);

// A negative binding is disabled. Nonnegative bindings require readable storage.
// The return re-reads the byte after the OR, including when raw aliases output.
std::uint32_t map_input_byte(std::uint32_t* output, std::int16_t index,
                           std::uint32_t bit, const std::uint8_t* raw);
} // namespace th20
