#pragma once

#include "Vector2.hpp"

namespace th20 {
// Normalize a 2D vector (used by bullet command 11). A near-zero input is
// returned unchanged.
void normalize_vector2(Vector2& output, const Vector2& input);
} // namespace th20
