#pragma once
#include <cstdint>
namespace th20 {
// C callbacks registered at 0x00487B10; they forward to the CardInf tick
// and draw methods.
std::int32_t __cdecl card_tick_callback(void* card);
std::int32_t __cdecl card_draw_callback(void* card);
}
