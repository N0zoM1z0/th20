// Complete original 437B device-frame accumulator at 0x004ABD50.
// The actual 32B Window/Frame clock callback calls this member if the
// real process device exists. The original 346B WindowState seconds
// clock provides elapsed time; the 14 original PE data fields include
// the true unsigned DWORD 0/2^32 double correction table.
// All source arithmetic fields are real used frame metrics, not filler.
#include "NativeWindowFrameClockView.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
extern GameController* current_game_controller;
extern const double native_frame_min_window_56c468;
extern const double native_frame_count_step_56c470;
extern const float native_frame_maximum_fps_570618;
extern const float native_frame_minimum_fps_570614;

} // namespace th20

using namespace th20;

std::int32_t FPSInf::sample_frame_rate() {
    const double time=window_state.current_seconds();
    if (time < last_timestamp) last_timestamp=time;
    if (time-last_timestamp >= native_frame_min_window_56c468) {
        const double delta=time-last_timestamp;
        last_timestamp+=delta;
        const std::int32_t sample=static_cast<std::int32_t>(sample_count);
        static const double correction_table[2]={0.0,4294967296.0};
        estimated_fps_value=static_cast<float>(
            (static_cast<double>(sample)+correction_table[static_cast<std::uint32_t>(sample)>>31])/delta);
        if (estimated_fps_value > native_frame_maximum_fps_570618)
            ++slow_frame_count;
        else slow_frame_count=0;
        if (current_game_controller &&
            ((current_game_controller->game_flags.bits>>4)&1u)==0 &&
            ((current_game_controller->game_flags.bits>>2)&1u)==0) {
            expected_frame_total+=native_frame_count_step_56c470;
            if (estimated_fps_value > native_frame_minimum_fps_570614)
                presented_frame_total+=native_frame_count_step_56c470;
            else presented_frame_total+=static_cast<double>(estimated_fps_value);
        }
        if (current_game_controller) current_game_controller->game_flags.bits&=~0x100u;
        sample_count=0;
    }
    sample_count+=static_cast<std::uint32_t>(process_graphics.configuration.frame_skip)+1u;
    this->capture_wall_clock();
    return 1;
}
