// Enables depth writes: flushes the animation pool, then sets render state
// 14 (D3DRS_ZWRITEENABLE, IDirect3DDevice9 vtable slot +0xE4) and caches it
// in depth_write_state.
#include "SystemProtocol.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
#if defined(_M_IX86)
static_assert(offsetof(Graphics,depth_write_state)==0xDBC);
#endif
std::int32_t __fastcall graphics_enable_depth_writes(Graphics* graphics) {
    if (graphics->depth_write_state != graphics_state_cache::enabled) {
        current_animation_pool->flush_draws();
        graphics->depth_write_state = graphics_state_cache::enabled;
        return graphics->device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    } else {
        return 0;
    }
}
}
