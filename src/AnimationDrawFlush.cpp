// Complete native-exact 192-byte SprtCtrlInf submission-queue
// flush at original 0x004455C0. Original D3D9 DrawPrimitiveUP evaluates
// the true virtual call receiver before the source argument temporaries;
// both named arguments are written during the original call expression.
// Confirmed with all four independently PE-attested relocation operands.
// Keep unknown multi-megabyte owner fields as separately native-attested
// offsets instead of inventing a padded 130-MiB Renderer layout.
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {
void SprtCtrlInf::flush_draws() {
    if (quad_count != 0) {
        graphics_api::Device* device = process_graphics.get_device();
        device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
        graphics_api::Device* draw_device = process_graphics.get_device();
        std::uint32_t primitive_count;
        void* stream;
        draw_device->DrawPrimitiveUP(
            D3DPT_TRIANGLELIST,
            (primitive_count = quad_count * 2),
            (stream = textured_begin),
            sizeof(sprtVERTEXC));
        textured_begin = textured_current;
        quad_count = 0;
        ++draw_call_count;
    }
}
} // namespace th20
