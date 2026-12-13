#pragma once
#include "Vector2.hpp"
namespace th20 {
// The SHT option positions have four groups of 1, 2, 3 and 4
// two-dimensional offsets per focus state, and one record per stone.
struct OptionPositionGroups {
    Vector2 one[1], two[2], three[3], four[4];
};
struct StoneOptionPositions {
    OptionPositionGroups focus_states[2];
};
static_assert(sizeof(StoneOptionPositions) == 0xa0);

}
