#include "SprtCtrlInf.hpp"
namespace th20 {
// Selects the renderer view that newly spawned animations join.
void SprtCtrlInf::select_view(std::int32_t value) {
    spawn_view = value;
}
}
