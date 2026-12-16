#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

// Mixed integer/float ANM script variables, stored as AnimationBase::variables.
// Slots without a known role keep their generic script-variable names
// (int_var0..5, float_var0..6). The mode-specific aliases below come from the
// renderer call signatures; one slot can mean different things in different
// ANM modes.
struct AnmVariables {
    // Variable slot 10000 is a script-owned word whose role depends on the
    // consuming animation path. These aliases name observed count uses; they
    // are one storage word, not additional state or a universal fixed meaning.
    union {
        std::int32_t int_var0;
        std::int32_t geometry_vertex_count;
        std::int32_t draw_shape_count;
        std::int32_t particle_grid_count;
    };
    union {
        std::int32_t int_var1;
        std::int32_t geometry_uv_v_span;
    };
    std::int32_t int_var2, int_var3;
    union {
        float float_var0;
        float rounded_shape_radius;
        float ring_center_radius;             // Draw modes 39-41
        float mode24_25_angular_span;
        float mode47_ring_thickness;
        float mode48_triangle_radius;
    };
    union {
        float float_var1;
        float ring_thickness;                 // Draw modes 39-41
        float mode24_25_half_height;
        float mode47_ring_center_radius;
    };
    union {
        float float_var2;
        float mode24_25_base_radius;
    };
    union {
        float float_var3;
        float mode24_25_center_angle;
    };
    float float_var4, float_var5;
    union {
        float float_var6;
        float particle_grid_angle_offset;
    };
    std::int32_t int_var4, int_var5;
    float random_float_scale, random_angle_scale;
    std::int32_t random_int_bound;
    AnmVariables();
};

static_assert(sizeof(AnmVariables) == 64);
static_assert(offsetof(AnmVariables, int_var0) == 0);
static_assert(offsetof(AnmVariables, geometry_vertex_count) == 0);
static_assert(offsetof(AnmVariables, draw_shape_count) == 0);
static_assert(offsetof(AnmVariables, particle_grid_count) == 0);
static_assert(offsetof(AnmVariables, int_var1) == 4);
static_assert(offsetof(AnmVariables, geometry_uv_v_span) == 4);
static_assert(offsetof(AnmVariables, float_var0) == 16);
static_assert(offsetof(AnmVariables, rounded_shape_radius) == 16);
static_assert(offsetof(AnmVariables, ring_center_radius) == 16);
static_assert(offsetof(AnmVariables, ring_thickness) == 20);
static_assert(offsetof(AnmVariables, mode24_25_angular_span) == 16);
static_assert(offsetof(AnmVariables, mode47_ring_thickness) == 16);
static_assert(offsetof(AnmVariables, mode48_triangle_radius) == 16);
static_assert(offsetof(AnmVariables, mode24_25_half_height) == 20);
static_assert(offsetof(AnmVariables, mode47_ring_center_radius) == 20);
static_assert(offsetof(AnmVariables, mode24_25_base_radius) == 24);
static_assert(offsetof(AnmVariables, mode24_25_center_angle) == 28);
static_assert(offsetof(AnmVariables, float_var6) == 0x28);
static_assert(offsetof(AnmVariables, particle_grid_angle_offset) == 0x28);
static_assert(offsetof(AnmVariables, int_var4) == 44);
static_assert(offsetof(AnmVariables, random_int_bound) == 60);

} // namespace th20
