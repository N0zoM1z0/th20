// Whole original 352-byte renderer quad batch append at 0x0043E9B0.
// Six complete 28-byte POD vertices are naturally copied via native x86
// rep movsd, with capacity checked against the actual original pool tail.
// All field offsets are original game owner byte offsets: no padded owner
// or separate render manager is allocated, and no assembler is involved.
#include "SprtCtrlInf.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>
namespace th20 {
std::int32_t SprtCtrlInf::append_quad(sprtVERTEXC* source) {
    // Six vertices must fit before the native fixed-capacity pool tail.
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
