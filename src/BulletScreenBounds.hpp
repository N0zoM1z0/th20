#pragma once
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
// Nonzero if the position, with the given half extents, is outside the
// screen. Used by bullet cancellation.
std::int32_t bullet_position_outside_screen(const FVector& position,
                                            float half_width, float half_height);
} // namespace th20
