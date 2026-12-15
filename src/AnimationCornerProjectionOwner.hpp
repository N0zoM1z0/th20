#pragma once
// Data shared by the corner projection methods. Neither method uses its
// receiver, and the original class name is unknown.
#include "Animation.hpp"
#include "Vector3.hpp"
namespace th20 {
struct QuadAnchorOffsets { float corners[3][4]; };
static_assert(sizeof(QuadAnchorOffsets) == 0x30);
extern const QuadAnchorOffsets quad_anchor_offsets[2];
extern FVector corner_projection_origin;
}
