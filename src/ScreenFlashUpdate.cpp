// ScreenInf flash callback (0x00424350). Alpha is the high byte of the
// configured color.
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include "ScreenShakeChannels.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_flash(void* task) {
    const std::uint32_t alpha=(static_cast<ScreenInf*>(task)->flash_color>>24)&0xffu;
    if (screen_effect_cancel_frames!=0) return chain_action::shutdown;

    if (static_cast<ScreenInf*>(task)->timer.less_than(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) {
        static_cast<ScreenInf*>(task)->alpha = alpha - static_cast<std::int32_t>(
            static_cast<ScreenInf*>(task)->timer.fraction() *
            static_cast<float>(alpha) /
            static_cast<float>(static_cast<std::int32_t>(
                static_cast<ScreenInf*>(task)->duration)));
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->alpha)<0)
            static_cast<ScreenInf*>(task)->alpha=0;
    } else {
        static_cast<ScreenInf*>(task)->alpha=0;
        static_cast<ScreenInf*>(task)->flash_count=static_cast<std::uint32_t>(
            static_cast<ScreenInf*>(task)->flash_count-1u);
        if (static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->flash_count)<=0) return chain_action::shutdown;
        static_cast<ScreenInf*>(task)->timer=0;
    }
    static_cast<ScreenInf*>(task)->timer++;
    return chain_action::continue_chain;
}
}
