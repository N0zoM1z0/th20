// ScreenInf solid-alpha update callback (0x00424460).
#include "SystemProtocol.hpp"
#include "ScreenInf.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_solid(void* task) {
    static_cast<ScreenInf*>(task)->alpha=0xffu;
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->duration))) return chain_action::shutdown;
    static_cast<ScreenInf*>(task)->timer++;
    return chain_action::continue_chain;
}
}
