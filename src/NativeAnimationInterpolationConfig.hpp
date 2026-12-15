#pragma once
// Native VectorInterpolation (84B) config and SprtInf+0x8C forwarding.
// The original current/Timer offsets come from actual typed Interpolation.
#include "Interpolation.hpp"
#include "Animation.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
static_assert(offsetof(AnimationBase,position_interpolation)==0x8C);
}
