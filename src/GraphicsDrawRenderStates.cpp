// Graphics render-state cache transitions used by the SprtInf draw
// dispatcher. IDirect3DDevice9 vtable slot +0xE4 is SetRenderState.
#include "SystemProtocol.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
#if defined(_M_IX86)
static_assert(offsetof(Graphics, fog_enable_state) == 0xDB8);
static_assert(offsetof(Graphics, depth_write_state) == 0xDBC);
#endif

std::int32_t __fastcall graphics_enable_fog(Graphics* graphics) {
    if (graphics->fog_enable_state != graphics_state_cache::enabled) {
        current_animation_pool->flush_draws();
        graphics->fog_enable_state = graphics_state_cache::enabled;
        return graphics->device->SetRenderState(D3DRS_FOGENABLE, TRUE);
    } else {
        return 0;
    }
}

std::int32_t __fastcall graphics_disable_fog(Graphics* graphics) {
    if (graphics->fog_enable_state != graphics_state_cache::disabled) {
        current_animation_pool->flush_draws();
        graphics->fog_enable_state = graphics_state_cache::disabled;
        return graphics->device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    } else {
        return 0;
    }
}

std::int32_t __fastcall graphics_disable_depth_writes(Graphics* graphics) {
    if (graphics->depth_write_state != graphics_state_cache::disabled) {
        current_animation_pool->flush_draws();
        graphics->depth_write_state = graphics_state_cache::disabled;
        return graphics->device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    } else {
        return 0;
    }
}

} // namespace th20
