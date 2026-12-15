// Original 239B ScreenInf fade-in update callback at 0x00424260.
#include "NativeScreenEffect.hpp"
#include "NativeScreenShakeChannels.hpp"
#include "GameController.hpp"
#include <cstdint>
namespace th20 {
extern GameInf* current_game_controller;
std::int32_t __cdecl screen_update_fade_in(void* task) {
    if (screen_effect_cancel_frames!=0) return 7;
    if (static_cast<ScreenInf*>(task)->param1!=0) {
        if (static_cast<ScreenInf*>(task)->timer.less_than(
                static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1))) {
            static_cast<ScreenInf*>(task)->alpha=static_cast<std::uint32_t>(
                static_cast<std::int32_t>((static_cast<ScreenInf*>(task)->timer.fraction()*
                    255.0f)/static_cast<float>(static_cast<std::int32_t>(
                        static_cast<ScreenInf*>(task)->param1))));
        } else {
            static_cast<ScreenInf*>(task)->alpha=0xffu;
        }
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    }
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1)+2)) return 7;
    if (current_game_controller==nullptr || current_game_controller->update_suppressed()==0)
        static_cast<ScreenInf*>(task)->timer++;
    return 1;
}
}
