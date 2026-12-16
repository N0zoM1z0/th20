#pragma once
#include "Vector3.hpp"

namespace th20 {
// Nonzero if the position, expanded by the radii, lies outside the
// playfield rectangle (vertical midpoint 224). NaN compares as in the original.
int bullet_outside_rectangle(const FVector& position, float radius_x,
                             float radius_y, float width, float height);
} // namespace th20
