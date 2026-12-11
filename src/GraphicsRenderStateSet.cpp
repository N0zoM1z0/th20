#include "Graphics.hpp"
#include "AnimationRuntimeOwner.hpp"

namespace th20 {

// State changes must follow the pending renderer batch, not precede it.
int NativeGraphicsModeAction::set_render_state_4d9db0(int mode, int value) {
    current_animation_pool->flush_draws();
    return static_cast<Graphics*>(this)->device->SetRenderState(
        static_cast<D3DRENDERSTATETYPE>(mode), static_cast<DWORD>(value));
}

} // namespace th20
