#pragma once
#include "Vector3.hpp"
#include "Vector2.hpp"
#include "FogValue.hpp"
#include <cstdint>
namespace th20 {
// Default construction preserves matrix elements, as in the native SDK value.
struct TransformMatrix {
    float elements[4][4];
    TransformMatrix();
};
struct NativeViewport {
    std::uint32_t x, y, width, height;
    float min_z, max_z;
};
struct ViewportState {
    FVector position, facing, up, view_direction;
    FVector right, position_offset, facing_offset;
    float field_of_view;
    std::uint32_t unread_target_width, unread_target_height;
    TransformMatrix view, projection;
    NativeViewport viewport;
    std::uint32_t unread_kind;
    std::int32_t offset_x, offset_y;
    NativeViewport adjusted_viewport;
    Vector2 clip_min, clip_max;
    Vector2 points[3];
    FVector final_vector;
    FogValue fog;
    ViewportState();
};
static_assert(sizeof(ViewportState)==0x16c);
}
