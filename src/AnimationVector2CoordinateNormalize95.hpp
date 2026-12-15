#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"

namespace th20 {
// Original 95-byte screen-coordinate normalization leaf at 0x00438EB0.
void normalize_coordinates(Vector2* output, const FVector* input);
} // namespace th20
