#include "Configuration.hpp"
namespace th20 {
Configuration::Configuration() noexcept
    : version(0x200002), size(sizeof(Configuration)), saved_view_devices{},
      pad_axis_threshold_x(600), pad_axis_threshold_y(600), alternate_pixel_format(0), music_mode(1), sound_effects_enabled(1),
      saved_display_mode(8), frame_skip(0), unused_three_way_option(2), music_volume(100), effect_volume(80),
      unread_option_after_volumes(0), presentation_mode(2), scale_choice(0), unread_option_flag{},
      saved_window_x(-2147483647-1), saved_window_y(-2147483647-1), unread_option_after_window(1),
      trailing_option_first(0), trailing_option_second(0), trailing_option_third(0), trailing_option_fourth(0), trailing_option_fifth(0), trailing_option_sixth(0),
      trailing_option_seventh(1), trailing_option_eighth(0), trailing_option_ninth(0), trailing_option_tenth(0), trailing_option_eleventh(0), trailing_option_twelfth(0),
      trailing_option_thirteenth(0), trailing_option_fourteenth(0), trailing_option_fifteenth(0), trailing_option_sixteenth(0), trailing_option_seventeenth(0), trailing_counter_pair{} {}
}
