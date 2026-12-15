// Renderer quad batch append (0x0043E9B0). Six 28-byte vertices are copied
// with rep movsd after checking capacity against the pool tail.
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>
namespace th20 {
std::int32_t SprtCtrlInf::append_quad(sprtVERTEXC* source) {
    // Six vertices must fit before the end of the fixed-capacity pool.
    if (!(&textured_current[0] < &textured_vertices[0xFFFFA])) return 1;
    textured_current[0] = source[0];
    textured_current[3] = source[1];
    textured_current[1] = textured_current[3];
    textured_current[4] = source[2];
    textured_current[2] = textured_current[4];
    textured_current[5] = source[3];
    textured_current += 6;
    ++quad_count;
    return 0;
}

} // namespace th20
