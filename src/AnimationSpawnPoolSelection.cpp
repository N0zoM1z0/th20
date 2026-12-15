#include "SprtCtrlInf.hpp"

namespace th20 {
int SprtCtrlInf::prefer_alternate() {
    return alternate_view;
}
RendererGroup* SprtCtrlInf::choose_renderer(int view) {
    auto* const views = &renderers;
    return &(*views)[view];
}
} // namespace th20
