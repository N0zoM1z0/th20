// ScreenInf envelope callback (0x004244C0). Screen values are
// written into the Graphics viewport points.
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "GameController.hpp"
#include "GameRandom.hpp"
#include <cstdint>
namespace th20 {
extern std::int32_t screen_effect_cancel_frames;
extern GameInf* current_game_controller;
extern GameRandom progress_random;

std::int32_t __cdecl screen_update_envelope(void* task) {
    if (screen_effect_cancel_frames!=0) return chain_action::shutdown;
    if (current_game_controller!=nullptr) {
        if (current_game_controller->update_suppressed()!=0 ||
            current_game_controller->animation_frozen()!=0 ||
            ((current_game_controller->game_flags.bits>>game_flag::paused_bit)&1u)!=0 ||
            ((current_game_controller->game_flags.bits>>game_flag::gameplay_halted_bit)&1u)!=0 ||
            ((current_game_controller->game_flags.bits>>game_flag::stage_clearing_bit)&1u)!=0) return chain_action::continue_chain;
    } else {
        return chain_action::continue_chain;
    }

    reinterpret_cast<ScreenInf*>(task)->timer++;
    float progress;
    if (reinterpret_cast<ScreenInf*>(task)->timer.less_than(
            static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_rise))) {
        progress=reinterpret_cast<ScreenInf*>(task)->timer.fraction()/
            static_cast<float>(static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_rise));
    } else {
        if (static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->timer)<
            static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_rise)+
            static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_hold)) {
            progress=1.0f;
        } else {
            if (static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->timer)<
                static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_rise)+
                static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_hold)+
                static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_fall)) {
                progress=static_cast<float>(
                    reinterpret_cast<ScreenInf*>(task)->envelope_rise+
                    reinterpret_cast<ScreenInf*>(task)->envelope_hold+
                    reinterpret_cast<ScreenInf*>(task)->envelope_fall-
                    static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->timer))/
                    static_cast<float>(reinterpret_cast<ScreenInf*>(task)->envelope_fall);
            } else {
                return chain_action::shutdown;
            }
        }
    }
    progress=static_cast<float>(static_cast<std::int32_t>(reinterpret_cast<ScreenInf*>(task)->envelope_strength))*progress;

    switch (progress_random.bounded(3)) {
    case 0:
    default:
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=0.0f;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=0.0f;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=0.0f;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=0.0f;
        break;
    case 1: {
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=progress;
        const float scaled=progress*window_state.scale;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        break;
    }
    case 2: {
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=-progress;
        const float scaled=(-progress)*window_state.scale;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].x=scaled;
        break;
    }
    }

    switch (progress_random.bounded(3)) {
    case 0:
    default:
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=0.0f;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=0.0f;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=0.0f;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=0.0f;
        break;
    case 1: {
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=progress;
        const float scaled=progress*window_state.scale;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        break;
    }
    case 2: {
        process_graphics.viewports[3].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=-progress;
        const float scaled=(-progress)*window_state.scale;
        process_graphics.viewports[1].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[0].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        process_graphics.viewports[5].points[reinterpret_cast<ScreenInf*>(task)->point_index].y=scaled;
        break;
    }
    }

    return chain_action::continue_chain;
}
}
