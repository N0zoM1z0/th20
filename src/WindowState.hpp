#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

struct HWND__;
struct HINSTANCE__;

namespace th20 {

union WindowFlags {
    std::uint32_t word;
    struct Bits {
        std::uint32_t started : 1 = 0;
        std::uint32_t device_reset : 1 = 0;
        std::uint32_t unlimited : 1 = 0;
        std::uint32_t startup_dialog_state : 2 = 0;
        std::uint32_t bit5 : 1 = 0;
        std::uint32_t bit6 : 1 = 0;
        std::uint32_t bit7 : 1 = 0;
        std::uint32_t retained : 24;
        Bits();
    } bits;
};

// Native global construction and frame/path consumers establish these fields.
// Unnamed fields retain their observed storage; natural alignment supplies the
// actual inter-member gaps. The native constructor is defined in WindowLifetime.cpp.
struct WindowState {
    WindowState() noexcept;
    HWND__* window;
    HWND__* previous_window;
    std::int32_t quit_requested;
    HINSTANCE__* instance;
    std::int32_t nominal_width, nominal_height;
    std::int32_t playfield_width, playfield_height;
    std::int32_t offset_x, offset_y;
    std::int32_t playfield_left[2], playfield_top[2];
    std::int32_t mesh_offset_x[2], mesh_offset_y[2];
    std::int32_t scaled_playfield_left[2], scaled_playfield_top[2];
    std::int32_t centered_playfield_origin_x, centered_playfield_origin_y, scaled_playfield_origin_x, scaled_playfield_origin_y;
    std::uint8_t active, cursor_latch;
    std::uint32_t startup_status;
    std::int8_t draw_counter;
    // Win32 performance counter storage: two word lanes and an unsigned quad view.
    union PerformanceCounter {
        std::uint32_t words[2];
        std::uint64_t value;
    };
    PerformanceCounter performance_frequency, performance_origin;
    std::uint8_t force_disable_vsync;
    char user_data_directory[0x1000];
    char module_directory[0x1000];
    std::uint8_t saved_screen_saver, saved_low_power, saved_power_off;
    std::int32_t display_mode_value;
    WindowFlags flags;
    std::uint32_t reset_delay;
    double unused_double_after_reset_delay;
    // The 640x480 render target multiplied by scale.
    std::int32_t scaled_width, scaled_height;
    std::int32_t client_width, client_height;
    std::int32_t display_width, display_height, viewport_width, viewport_height;
    // Render scale chosen by compute_layout: 1, 1.5 or 2.
    float scale;
    double current_time, previous_time, next_update_time, clock_offset;
    double previous_draw_time, current_draw_time;
    std::int32_t unused_after_draw_times;
    // Milliseconds left before the next 1/60 s frame boundary, computed by
    // present_scheduled before it waits for vertical blank.
    std::int32_t sleep_budget;
    // Selects the present_sleep entry: 0 by default, 1 on the title screen
    // and 2 from the fifth gameplay frame.
    std::uint32_t present_sleep_profile;
    // Adaptive sleep after Present. current_ms follows the frame's sleep
    // budget down at once and climbs by one millisecond after every 15 frames
    // with spare time, up to maximum_ms.
    struct PresentSleep {
        PresentSleep() noexcept;
        std::int32_t maximum_ms, current_ms, stable_frames;
        void reset(std::int32_t maximum);
    };
    PresentSleep present_sleep[4];

    // Folded original native getters: the physical 16B and 17B bodies
    // are already strict exact under other game-class aliases.
    HWND__* window_handle() const;
    HWND__* dialog_handle() const;
    void set_dialog_handle(HWND__* value);
    HINSTANCE__* instance_handle() const;
    float scale_value();
    std::int32_t centered_playfield_origin_x_value();
    std::int32_t centered_playfield_origin_y_value();
    std::int32_t scaled_playfield_origin_x_value();
    std::int32_t scaled_playfield_origin_y_value();
    std::int32_t display_mode() const;
    std::int32_t mesh_view_x(std::int32_t index) const;
    std::int32_t mesh_view_y(std::int32_t index) const;
    std::int32_t mesh_width() const;
    std::int32_t mesh_height() const;
    std::uint32_t needs_device_reset() const;
    void set_draw_counter(std::int8_t value);
    void set_device_reset(std::uint32_t value);
    void set_reset_delay(std::uint32_t value);
    void restore_system_settings();
    void request_integrity_exit();

    // Screen layout members; several bodies fold with identical game getters
    // and setters that are already credited under other class aliases.
    std::int32_t nominal_width_value();
    std::int32_t nominal_height_value();
    std::int32_t offset_x_value();
    std::int32_t offset_y_value();
    std::int32_t playfield_width_value();
    std::int32_t playfield_height_value();
    void set_nominal_width(std::int32_t value);
    void set_nominal_height(std::int32_t value);
    void set_playfield_width(std::int32_t value);
    void set_playfield_height(std::int32_t value);
    void set_offset_x(std::int32_t value);
    void set_offset_y(std::int32_t value);
    void set_playfield_left(std::int32_t index, std::int32_t value);
    void set_playfield_top(std::int32_t index, std::int32_t value);
    void set_mesh_offset_x(std::int32_t index, std::int32_t value);
    void set_mesh_offset_y(std::int32_t index, std::int32_t value);
    void set_scaled_playfield_left(std::int32_t index, std::int32_t value);
    void set_scaled_playfield_top(std::int32_t index, std::int32_t value);
    void set_centered_playfield_origin_x(std::int32_t value);
    void set_centered_playfield_origin_y(std::int32_t value);
    void set_scaled_playfield_origin_x(std::int32_t value);
    void set_scaled_playfield_origin_y(std::int32_t value);
    void set_display_mode(std::int32_t value);
    void compute_layout(std::int32_t choose_scale);
    void set_window(HWND__* value);
    std::int32_t create_window(HINSTANCE__* instance);
    std::int32_t initialize_paths();
    std::int32_t initialize_graphics_device();
    std::uint32_t reset_delay_value();
    void add_reset_delay(std::int32_t delta);

    // Frame loop. WinMain calls one runner per message-free iteration:
    // run_frame_scheduled when flags.unlimited is set, run_frame_vsync when
    // the device presents every vertical blank without frame skip, otherwise
    // run_frame_fixed_step. Each runner updates the function chain, draws
    // every (frame_skip + 1)th frame and presents it.
    std::int32_t run_frame_scheduled();
    std::int32_t run_frame_fixed_step();
    std::int32_t run_frame_vsync();
    // Present variants: after waiting for vertical blank and sleeping the
    // adaptive budget, immediately, or after pacing to 1/60 s.
    void present_scheduled();
    void present_immediately();
    void present_paced();
    // Flushes the capture renderer and writes a snapshot on request.
    void prepare_present();
    // Returns zero; called at the end of every runner. The body folds with
    // other zero-returning members at 0x00412540.
    std::int32_t end_frame();
    PresentSleep* active_present_sleep();
    // Seconds since window creation from QueryPerformanceCounter, or from
    // timeGetTime without a performance counter. The body reads the
    // window_state global directly rather than this.
    double current_seconds();
};

static_assert(sizeof(WindowFlags) == 4);
static_assert(sizeof(WindowState::PresentSleep) == 12);
// Portable tests exercise the same member bodies; only x86 claims this layout.
static_assert(sizeof(void*) != 4 || sizeof(WindowState) == 0x2138);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, draw_counter) == 0x70);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, performance_frequency) == 0x78);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, user_data_directory) == 0x89);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, display_mode_value) == 0x208c);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, flags) == 0x2090);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, unused_double_after_reset_delay) == 0x2098);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, current_time) == 0x20c8);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, playfield_width) == 0x18);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, playfield_height) == 0x1c);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, offset_x) == 0x20);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, offset_y) == 0x24);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, mesh_offset_x) == 0x38);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, mesh_offset_y) == 0x40);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, scaled_width) == 0x20a0);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, scaled_height) == 0x20a4);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, scale) == 0x20c0);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, present_sleep_profile) == 0x2100);
static_assert(sizeof(void*) != 4 || offsetof(WindowState, present_sleep) == 0x2104);

// Process storage constructed at startup, before window creation.
extern WindowState window_state;
void bring_window_to_foreground(HWND__* window);
int is_japanese_user_locale();

} // namespace th20
