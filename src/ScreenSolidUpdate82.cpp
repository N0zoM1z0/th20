// Original 82B ScreenInf solid-alpha update callback at 0x00424460.
#include "NativeScreenEffect.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __cdecl screen_update_solid(void* task) {
    static_cast<ScreenInf*>(task)->alpha=0xffu;
    if (static_cast<ScreenInf*>(task)->timer.at_least(
            static_cast<std::int32_t>(static_cast<ScreenInf*>(task)->param1))) return 7;
    static_cast<ScreenInf*>(task)->timer++;
    return 1;
}
}
