#pragma once
// 0x3D4-byte polygon segment used by EffectLineSpark2Inf.
#include "Vector2.hpp"
#include "EffectParameters.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
namespace th20 {
struct PolygonSegment {
    std::array<Vector2,61> perimeter;
    std::array<PackedColor,61> colors;
    std::array<float,62> radius;

    PolygonSegment() noexcept;
    void draw_polygon_outline(const Vector2* center);
    void draw_polygon_fan(const Vector2* center);
    void initialize_palette(std::uint32_t diffuse_color);
    void update_polygon_dynamics(float limit);
};
static_assert(sizeof(PolygonSegment)==0x3D4);
static_assert(offsetof(PolygonSegment,perimeter)==0);
static_assert(offsetof(PolygonSegment,colors)==0x1E8);
static_assert(offsetof(PolygonSegment,radius)==0x2DC);
}
