// Renderer teardown. The storage, including the pool and both resident
// animations, is shared with the constructor.
#include "SprtCtrlInf.hpp"

namespace th20 {

void __fastcall retire_all_renderer(RendererGroup* renderer);

SprtCtrlInf::~SprtCtrlInf() noexcept {
    retire_all_renderer(&renderers[0]);
}

} // namespace th20
