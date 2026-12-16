// ScreenInf fade-out callback (0x004240C0).
#include "ScreenInf.hpp"
#include "ScreenShakeChannels.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_fade_out(void* task) {
    if (screen_effect_cancel_frames!=0) return 7;
    if (static_cast<ScreenInf*>(task)->duration!=0) {
        const float fraction=static_cast<ScreenInf*>(task)->timer.fraction();
        static_cast<ScreenInf*>(task)->alpha=static_cast<std::uint32_t>(
            static_cast<std::int32_t>(255.0f-
                (fraction*255.0f)/static_cast<float>(
                    static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))));
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    }
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) return 7;
    static_cast<ScreenInf*>(task)->timer++;
    return 1;
}
}
