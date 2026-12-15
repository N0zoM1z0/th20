#include "SprtCtrlInf.hpp"

namespace th20 {
int SprtCtrlInf::prefer_alternate_44c8a0() {
    return alternate_view;
}
RendererGroup* SprtCtrlInf::choose_renderer_44c8c0(int view) {
    auto* const views = &renderers;
    return &(*views)[view];
}
} // namespace th20
