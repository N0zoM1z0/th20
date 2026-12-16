#pragma once

#include "Vector3.hpp"
#include "Vector2.hpp"
#include <cstdint>

namespace th20 {

// XY operations leave the destination's z unchanged. Rotation allows aliasing.
void polar(FVector& destination, float direction, float length);
// Writes a polar pair to two separate script variables.
void polar_components(float* x, float* y, float direction, float length);
void ellipse_polar(FVector& destination, float direction, float axis_x, float axis_y);
// Below magnitude 0.01, the input is multiplied instead of divided.
// destination may alias input.
void normalize_to_length(FVector& destination, const FVector& input, float length);
// Rotates only X and Y; the Vector2 and FVector instantiations share one body.
template<class Coordinate>
void rotate_xy(Coordinate& destination, const Coordinate& input, float direction);
// Processes elements in order, so destination may equal input; each
// destination z is left unchanged.
template<class Coordinate>
void rotate_xy_array(Coordinate* destination, const Coordinate* input,
                     float direction, std::uint32_t count);
float vector_direction(const FVector& input);
float floor_scalar(float value);
float angle_difference(float first, float second);

} // namespace th20
