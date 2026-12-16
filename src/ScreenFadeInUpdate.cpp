// ScreenInf fade-in update callback (0x00424260).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "ScreenShakeChannels.hpp"
#include "GameController.hpp"
#include <cstdint>
namespace th20 {
extern GameInf* current_game_controller;
std::int32_t __cdecl screen_update_fade_in(void* task) {
    if (screen_effect_cancel_frames!=0) return chain_action::shutdown;
    if (static_cast<ScreenInf*>(task)->duration!=0) {
        if (static_cast<ScreenInf*>(task)->timer.less_than(
                static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) {
            static_cast<ScreenInf*>(task)->alpha=static_cast<std::uint32_t>(
                static_cast<std::int32_t>((static_cast<ScreenInf*>(task)->timer.fraction()*
                    255.0f)/static_cast<float>(static_cast<std::int32_t>(
                        static_cast<ScreenInf*>(task)->duration))));
        } else {
            static_cast<ScreenInf*>(task)->alpha=0xffu;
        }
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    }
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration)+2)) return chain_action::shutdown;
    if (current_game_controller==nullptr || current_game_controller->update_suppressed()==0)
        static_cast<ScreenInf*>(task)->timer++;
    return chain_action::continue_chain;
}
}
