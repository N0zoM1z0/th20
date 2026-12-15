#pragma once
#include <cstdint>
namespace th20 {
// Borrowed non-allocating views on the original CardInf and its HUD owner.
// Real CardInf storage/offsets are defined in CardInf.hpp; the HUD prefix before
// +0x3344 remains unspecified, so this is not a fake padded aggregate.
// The original registration at 0x00487B10 publishes two C callbacks:
// Update enters the exact 875B CardInf tick; draw enters the now exact
// 797B CardInf Draw. Both bridges are distinct strict-exact 13B heads.
std::int32_t __cdecl card_tick_callback_4885d0(void* card);
std::int32_t __cdecl card_draw_callback_488680(void* card);
}
