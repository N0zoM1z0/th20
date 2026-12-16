// ScreenInf hold callback (0x00424180).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_hold(void* task) {
    if (static_cast<ScreenInf*>(task)->release_requested==0) {
        if (static_cast<ScreenInf*>(task)->duration!=0 &&
            static_cast<ScreenInf*>(task)->timer.at_most(
                static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) {
            static_cast<ScreenInf*>(task)->alpha=static_cast<std::uint32_t>(
                static_cast<std::int32_t>((static_cast<ScreenInf*>(task)->timer.fraction()*
                    128.0f)/static_cast<float>(static_cast<std::int32_t>(
                        static_cast<ScreenInf*>(task)->duration))));
        }
    } else {
        if (static_cast<ScreenInf*>(task)->timer.at_most(8)) {
            static_cast<ScreenInf*>(task)->alpha=0x80u-static_cast<std::uint32_t>(
                static_cast<std::int32_t>((static_cast<ScreenInf*>(task)->timer.fraction()*
                    128.0f)/8.0f));
        } else {
            return chain_action::shutdown;
        }
    }
    static_cast<ScreenInf*>(task)->timer++;
    return chain_action::continue_chain;
}
}
