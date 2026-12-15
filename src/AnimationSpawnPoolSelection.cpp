#include "SprtCtrlInf.hpp"

namespace th20 {
int SprtCtrlInf::prefer_alternate() {
    return spawn_view;
}
RendererGroup* SprtCtrlInf::choose_renderer(int view) {
    auto* const views = &renderers;
    return &(*views)[view];
}
} // namespace th20
