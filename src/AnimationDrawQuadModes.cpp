// Three renderer quad-draw mode wrappers. The four shared vertices are
// 28-byte sprtVERTEXC records.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "SpriteVertices.hpp"

namespace th20 {
static_assert(sizeof(sprtVERTEXC) == 0x1C);
std::int32_t SprtCtrlInf::draw_quad_mode0(SprtInf* animation) {
    setup_quad_a(animation, &screen_quad_vertices[0], &screen_quad_vertices[1],
                 &screen_quad_vertices[2], &screen_quad_vertices[3]);
    return render_quad(animation, 1);
}

std::int32_t SprtCtrlInf::draw_quad_mode1(SprtInf* animation) {
    setup_quad_b(animation, &screen_quad_vertices[0], &screen_quad_vertices[1],
                 &screen_quad_vertices[2], &screen_quad_vertices[3]);
    return render_quad(animation, 0);
}

std::int32_t SprtCtrlInf::draw_quad_mode2(SprtInf* animation) {
    setup_quad_a(animation, &screen_quad_vertices[0], &screen_quad_vertices[1],
                 &screen_quad_vertices[2], &screen_quad_vertices[3]);
    return render_quad(animation, 0);
}
std::int32_t SprtCtrlInf::draw_quad_mode4(SprtInf* animation) {
    if (prepare_quad_mode4(animation)) return -1;
    return render_quad(animation, 0);
}

std::int32_t SprtCtrlInf::draw_quad_mode5(SprtInf* animation) {
    prepare_quad_mode5(animation);
    std::int32_t result = render_quad(animation, 0);
    screen_quad_vertices[3].reciprocal_w = 1.0f;
    screen_quad_vertices[2].reciprocal_w = 1.0f;
    screen_quad_vertices[1].reciprocal_w = 1.0f;
    screen_quad_vertices[0].reciprocal_w = 1.0f;
    return result;
}

} // namespace th20
