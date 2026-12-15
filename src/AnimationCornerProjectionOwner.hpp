#pragma once
// Both native corner projection methods save an unused ECX receiver. The
// original source class name is unknown; no runtime state is allocated here.
#include "Animation.hpp"
#include "Vector3.hpp"
namespace th20 {
struct NativeQuadAxisLayout { float corners[3][4]; };
static_assert(sizeof(NativeQuadAxisLayout) == 0x30);
extern const NativeQuadAxisLayout quad_anchor_offsets[2];
extern FVector corner_projection_origin;
}
