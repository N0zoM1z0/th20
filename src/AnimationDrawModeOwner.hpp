#pragma once

// Receiver type with exactly the native ECX/stack method ABI of the existing
// AnimationPoolOwner. Name is provisional; no separate game owner is stored.
#include "AnimationRuntimeOwner.hpp"
#include <cstdint>

namespace th20 {
class SprtInf;
struct sprtVERTEXC;
extern sprtVERTEXC native_quad_vertices[4];

struct AnimationDrawModeOwner : AnimationPoolOwner {
    void setup_quad_a(SprtInf*, sprtVERTEXC*, sprtVERTEXC*,
                      sprtVERTEXC*, sprtVERTEXC*);
    void setup_quad_b(SprtInf*, sprtVERTEXC*, sprtVERTEXC*,
                      sprtVERTEXC*, sprtVERTEXC*);
    std::int32_t render_quad(SprtInf*, std::int32_t mode);
    std::int32_t draw_quad_mode0(SprtInf* animation);
    std::int32_t draw_quad_mode1(SprtInf* animation);
    std::int32_t draw_quad_mode2(SprtInf* animation);
    std::int32_t draw_quad_mode4(SprtInf* animation);
    std::int32_t draw_quad_mode5(SprtInf* animation);
    std::int32_t prepare_quad_mode4(SprtInf* animation);
    void prepare_quad_mode5(SprtInf* animation);
};

} // namespace th20
