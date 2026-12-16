// Graphics device matrix setup (0x004DA120): flushes the renderer, sets the
// D3D9 view and projection transforms and copies the viewport's first point
// into the renderer.
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include <d3d9.h>
#include <cstdint>
namespace th20 {
void Graphics::prepare_device(ViewportState* state) {
    if (current_animation_pool) {
        current_animation_pool->flush_draws();
    }
    process_graphics.get_device()->SetTransform(D3DTS_VIEW,
            reinterpret_cast<const D3DMATRIX*>(&state->view));
    process_graphics.get_device()->SetTransform(D3DTS_PROJECTION,
            reinterpret_cast<const D3DMATRIX*>(&state->projection));
    if (current_animation_pool) {
        reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_x) =
            *reinterpret_cast<const std::uint32_t*>(&state->points[0].x);
        reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_y) =
            *reinterpret_cast<const std::uint32_t*>(&state->points[0].y);
    }
}
}
