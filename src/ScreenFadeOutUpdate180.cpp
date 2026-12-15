// Original 180B ScreenInf fade-out callback at 0x004240C0.
#include "NativeScreenEffect.hpp"
#include "NativeScreenShakeChannels.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_fade_out(void* task) {
    if (screen_effect_cancel_frames!=0) return 7;
    if (static_cast<ScreenInf*>(task)->param1!=0) {
        const float fraction=static_cast<ScreenInf*>(task)->timer.fraction();
        static_cast<ScreenInf*>(task)->alpha=static_cast<std::uint32_t>(
            static_cast<std::int32_t>(255.0f-
                (fraction*255.0f)/static_cast<float>(
                    static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1))));
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    }
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1))) return 7;
    static_cast<ScreenInf*>(task)->timer++;
    return 1;
}
}
