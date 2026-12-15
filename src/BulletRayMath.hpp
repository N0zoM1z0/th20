#pragma once

#include "Vector2.hpp"

namespace th20 {

// 2D cross and dot products used by the screen-edge bullet command.
float cross_components(const Vector2& left, const Vector2& right);
float dot_components(const Vector2& left, const Vector2& right);

} // namespace th20
