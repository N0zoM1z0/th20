#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

// One device's bindings for the eight game actions (three such records).
// Keyboard entries are virtual-key codes, pad entries button indices; a
// negative value leaves the action unbound.
struct InputBindingSlots {
    std::int16_t shot = 0;
    std::int16_t bomb = 0;
    std::int16_t focus = 0;
    std::int16_t pause = 0;
    std::int16_t up = 0;
    std::int16_t down = 0;
    std::int16_t left = 0;
    std::int16_t right = 0;
    InputBindingSlots();
};
struct InputBindings {
    InputBindingSlots pad, alternate_pad, keyboard;
    InputBindings();
};

static_assert(sizeof(InputBindingSlots) == 16);
static_assert(sizeof(InputBindings) == 48);
static_assert(offsetof(InputBindings, alternate_pad) == 16);
static_assert(offsetof(InputBindings, keyboard) == 32);

// Option bits. The low nine are set individually; bits 9..31 are kept.
struct ConfigurationFlags {
    std::uint32_t force_16bit_textures : 1;
    std::uint32_t reference_rasterizer : 1;
    std::uint32_t disable_fog : 1;
    std::uint32_t disable_direct_input : 1;
    std::uint32_t preload_music : 1;
    std::uint32_t disable_vsync : 1;
    std::uint32_t disable_text_detection : 1;
    std::uint32_t show_startup_dialog : 1;
    std::uint32_t hold_shot_to_focus : 1;
    std::uint32_t unused_bits : 23;
    ConfigurationFlags();
};

static_assert(sizeof(ConfigurationFlags) == 4);

// Two words, read through an array index by InputInf::initialize_devices.
struct ConfigurationCounterPair { std::uint32_t values[2]; };
static_assert(sizeof(ConfigurationCounterPair) == 8);
struct ConfigurationByteFlag { std::uint8_t enabled:1, unused_bits:7; };
struct Configuration {
    std::uint32_t version, size;
    InputBindings bindings[2];
    ConfigurationCounterPair saved_view_devices;
    std::uint16_t pad_axis_threshold_x, pad_axis_threshold_y;
    std::uint8_t alternate_pixel_format, music_mode, sound_effects_enabled;
    std::int32_t saved_display_mode;
    std::uint8_t frame_skip, reserved_option, music_volume, effect_volume;
    std::uint8_t unread_option_after_volumes, presentation_mode, scale_choice;
    ConfigurationByteFlag unread_option_flag;
    ConfigurationFlags flags;
    std::int32_t saved_window_x, saved_window_y;
    std::uint32_t unread_option_after_window;
    std::uint8_t trailing_option_first, trailing_option_second, trailing_option_third, trailing_option_fourth, trailing_option_fifth, trailing_option_sixth;
    std::uint8_t trailing_option_seventh, trailing_option_eighth, trailing_option_ninth, trailing_option_tenth, trailing_option_eleventh, trailing_option_twelfth;
    std::uint8_t trailing_option_thirteenth, trailing_option_fourteenth, trailing_option_fifteenth, trailing_option_sixteenth, trailing_option_seventeenth;
    ConfigurationCounterPair trailing_counter_pair;
    Configuration() noexcept;
    std::int32_t save();
};
static_assert(sizeof(Configuration)==0xb0);
static_assert(offsetof(Configuration,flags)==0x84);
static_assert(offsetof(Configuration,trailing_counter_pair)==0xa8);

} // namespace th20
