#pragma once
#include <cstdint>
namespace th20 {
// These views borrow actual game process receivers without adding storage or
// synthesizing owner layouts. 0x005C60FC is the CardInf/play record archive owner.
extern const double native_card_tick_seconds_56fe60;
extern const double native_card_double_two_56fe68;
extern const double native_card_double_hundred_56fe70;
void __cdecl card_clock_update_487560();
}
