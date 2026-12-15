// Original 264B ScreenInf flash callback at 0x00424350.
// Alpha is the high byte of the configured color; Timer and repeat count
// are the real fields of the existing ScreenInf owner.
#include "NativeScreenEffect.hpp"
#include "NativeScreenShakeChannels.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_flash(void* task) {
    const std::uint32_t alpha=(static_cast<ScreenInf*>(task)->param3>>24)&0xffu;
    if (screen_effect_cancel_frames!=0) return 7;

    if (static_cast<ScreenInf*>(task)->timer.less_than(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1))) {
        static_cast<ScreenInf*>(task)->alpha = alpha - static_cast<std::int32_t>(
            static_cast<ScreenInf*>(task)->timer.fraction() *
            static_cast<float>(alpha) /
            static_cast<float>(static_cast<std::int32_t>(
                static_cast<ScreenInf*>(task)->param1)));
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    } else {
        static_cast<ScreenInf*>(task)->alpha=0;
        static_cast<ScreenInf*>(task)->param2=static_cast<std::uint32_t>(
            static_cast<ScreenInf*>(task)->param2-1u);
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param2)<=0) return 7;
        static_cast<ScreenInf*>(task)->timer=0;
    }
    static_cast<ScreenInf*>(task)->timer++;
    return 1;
}
}
