#pragma once
#include "FloatConstants.hpp"
#include <cstdint>
namespace th20 {
// These views borrow actual game process receivers without adding storage or
// synthesizing owner layouts. 0x005C60FC is the CardInf/play record archive owner.
void __cdecl card_clock_update();
}
