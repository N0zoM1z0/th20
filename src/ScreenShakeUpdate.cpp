// ScreenInf shake callback (0x004249F0). The shake offsets are
// written into the Graphics ViewportState::points fields.
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "WindowState.hpp"
#include "ScreenShakeChannels.hpp"
#include "Graphics.hpp"
#include "GameRandom.hpp"
#include <cstdint>
namespace th20 {
extern GameRandom progress_random;
std::int32_t __cdecl screen_update_shake(void* task) {
    if (screen_effect_cancel_frames!=0) return chain_action::shutdown;
    static_cast<ScreenInf*>(task)->timer++;
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) return chain_action::shutdown;

    float amplitude=static_cast<ScreenInf*>(task)->timer.fraction()*static_cast<float>(static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->shake_end_amplitude)-
        static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->shake_start_amplitude));
    amplitude/=static_cast<float>(static_cast<std::int32_t>(
        static_cast<ScreenInf*>(task)->duration));
    amplitude+=static_cast<float>(static_cast<std::int32_t>(
        static_cast<ScreenInf*>(task)->shake_start_amplitude));

    switch (progress_random.bounded(3)) {
    case 0:
    default:
        process_graphics.viewports[3].points[0].x=0.0f;
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].x=0.0f;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].x=0.0f;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].x=0.0f;
        break;
    case 1: {
        process_graphics.viewports[3].points[0].x=amplitude;
        const float scaled=amplitude*window_state.scale;
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        break;
    }
    case 2: {
        process_graphics.viewports[3].points[0].x=-amplitude;
        const float scaled=(-amplitude)*window_state.scale;
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].x=scaled;
        break;
    }
    }

    switch (progress_random.bounded(3)) {
    case 0:
    default:
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].y=0.0f;
        process_graphics.viewports[3].points[2].y=0.0f;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].y=0.0f;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].y=0.0f;
        break;
    case 1: {
        process_graphics.viewports[3].points[0].y=amplitude;
        const float scaled=amplitude*window_state.scale;
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        break;
    }
    case 2: {
        process_graphics.viewports[3].points[0].y=-amplitude;
        const float scaled=(-amplitude)*window_state.scale;
        process_graphics.viewports[1].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[0].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[5].points[static_cast<ScreenInf*>(task)->point_index].y=scaled;
        break;
    }
    }
    return chain_action::continue_chain;
}
}
