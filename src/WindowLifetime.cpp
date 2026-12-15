#include "WindowState.hpp"

namespace th20 {

WindowState::PresentSleep::PresentSleep() noexcept
    : maximum_ms(0), current_ms(0), stable_frames(0) {}

WindowState::WindowState() noexcept
    : window(nullptr), previous_window(nullptr), quit_requested(0), instance(nullptr),
      nominal_width(0), nominal_height(0), playfield_width(0), playfield_height(0),
      offset_x(0), offset_y(0), retained_28{}, retained_30{}, mesh_offset_x{}, mesh_offset_y{},
      retained_48{}, retained_50{}, field_0058(0), field_005c(0), field_0060(0), field_0064(0),
      active(0), cursor_latch(0), startup_status(0), draw_counter(0), performance_frequency{.words{}},
      performance_origin{.words{}}, field_0088(0), user_data_directory{}, module_directory{},
      saved_screen_saver(0), saved_low_power(0), saved_power_off(0), display_mode_value(2),
      flags{.bits{}}, reset_delay(0), field_2098(0.0),
      scaled_width(0), scaled_height(0), client_width(0), client_height(0),
      display_width(0), display_height(0), viewport_width(0), viewport_height(0),
      scale(0.0f), current_time(0.0), previous_time(0.0), next_update_time(0.0),
      clock_offset(0.0), previous_draw_time(0.0), current_draw_time(0.0),
      field_20f8(0), sleep_budget(0), present_sleep_profile(0) {}

WindowState window_state;

}
