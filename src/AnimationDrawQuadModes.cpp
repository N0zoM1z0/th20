// Quad draw modes 0-5. Modes 0/2 and 1 project the four shared vertices
// axis-aligned or rotated; modes 4 and 5 reuse the mode 6 and mode 7
// preparation (the original has one body for each pair).
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "SpriteVertices.hpp"

namespace th20 {
static_assert(sizeof(sprtVERTEXC) == 0x1C);
std::int32_t SprtCtrlInf::draw_quad_mode0(SprtInf* animation) {
    project_axis_aligned_corners(animation, &screen_quad_vertices[0].position, &screen_quad_vertices[1].position,
                 &screen_quad_vertices[2].position, &screen_quad_vertices[3].position);
    return render_quad(animation, 1);
}

std::int32_t SprtCtrlInf::draw_quad_mode1(SprtInf* animation) {
    project_rotated_corners(animation, &screen_quad_vertices[0].position, &screen_quad_vertices[1].position,
                 &screen_quad_vertices[2].position, &screen_quad_vertices[3].position);
    return render_quad(animation, 0);
}

std::int32_t SprtCtrlInf::draw_quad_mode2(SprtInf* animation) {
    project_axis_aligned_corners(animation, &screen_quad_vertices[0].position, &screen_quad_vertices[1].position,
                 &screen_quad_vertices[2].position, &screen_quad_vertices[3].position);
    return render_quad(animation, 0);
}
std::int32_t SprtCtrlInf::draw_quad_mode4(SprtInf* animation) {
    if (prepare_complex_mode6(animation)) return -1;
    return render_quad(animation, 0);
}

std::int32_t SprtCtrlInf::draw_quad_mode5(SprtInf* animation) {
    prepare_simple_mode7(animation);
    std::int32_t result = render_quad(animation, 0);
    screen_quad_vertices[3].reciprocal_w = 1.0f;
    screen_quad_vertices[2].reciprocal_w = 1.0f;
    screen_quad_vertices[1].reciprocal_w = 1.0f;
    screen_quad_vertices[0].reciprocal_w = 1.0f;
    return result;
}

} // namespace th20
