#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {

// State changes must follow the pending renderer batch, not precede it.
int Graphics::set_render_state(int mode, int value) {
    current_animation_pool->flush_draws();
    return this->device->SetRenderState(
        static_cast<D3DRENDERSTATETYPE>(mode), static_cast<DWORD>(value));
}

} // namespace th20
