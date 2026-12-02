#pragma once
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
// The native caller supplies the four projected corners and player index.
std::int32_t shot_corners_outside_view(const Vector3 (&corners)[4], std::int32_t player_index);
}
