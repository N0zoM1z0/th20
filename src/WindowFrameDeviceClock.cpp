// Device-frame accumulator (0x004ABD50), called by the frame clock dispatch.
// Elapsed time comes from WindowState::current_seconds.
#include "SystemProtocol.hpp"
#include "FPSInf.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
extern GameInf* current_game_controller;

} // namespace th20

using namespace th20;

std::int32_t FPSInf::sample_frame_rate() {
    const double time=window_state.current_seconds();
    if (time < last_timestamp) last_timestamp=time;
    if (time-last_timestamp >= 1.0) {
        const double delta=time-last_timestamp;
        last_timestamp+=delta;
        const std::int32_t sample=static_cast<std::int32_t>(sample_count);
        static const double correction_table[2]={0.0,4294967296.0};
        estimated_fps_value=static_cast<float>(
            (static_cast<double>(sample)+correction_table[static_cast<std::uint32_t>(sample)>>31])/delta);
        if (estimated_fps_value > 65.0f)
            ++slow_frame_count;
        else slow_frame_count=0;
        if (current_game_controller &&
            ((current_game_controller->game_flags.bits>>game_flag::paused_bit)&1u)==0 &&
            ((current_game_controller->game_flags.bits>>game_flag::loading_bit)&1u)==0) {
            expected_frame_total+=60.0;
            if (estimated_fps_value > 57.0f)
                presented_frame_total+=60.0;
            else presented_frame_total+=static_cast<double>(estimated_fps_value);
        }
        if (current_game_controller) current_game_controller->game_flags.bits&=~game_flag::updated_while_loading;
        sample_count=0;
    }
    sample_count+=static_cast<std::uint32_t>(process_graphics.configuration.frame_skip)+1u;
    this->capture_wall_clock();
    return 1;
}
