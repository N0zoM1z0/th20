// Original game Graphics render-state cache transitions from the SprtInf
// draw dispatcher. The native D3D9 vtable +0xE4 is SetRenderState.
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
#if defined(_M_IX86)
static_assert(offsetof(Graphics, fog_enable_state) == 0xDB8);
static_assert(offsetof(Graphics, depth_write_state) == 0xDBC);
#endif

std::int32_t __fastcall graphics_enable_fog(Graphics* graphics) {
    if (graphics->fog_enable_state != 1) {
        current_animation_pool->flush_draws();
        graphics->fog_enable_state = 1;
        return graphics->device->SetRenderState(D3DRS_FOGENABLE, 1);
    } else {
        return 0;
    }
}

std::int32_t __fastcall graphics_disable_fog(Graphics* graphics) {
    if (graphics->fog_enable_state != 0) {
        current_animation_pool->flush_draws();
        graphics->fog_enable_state = 0;
        return graphics->device->SetRenderState(D3DRS_FOGENABLE, 0);
    } else {
        return 0;
    }
}

std::int32_t __fastcall graphics_disable_depth_writes(Graphics* graphics) {
    if (graphics->depth_write_state != 0) {
        current_animation_pool->flush_draws();
        graphics->depth_write_state = 0;
        return graphics->device->SetRenderState(D3DRS_ZWRITEENABLE, 0);
    } else {
        return 0;
    }
}

} // namespace th20
