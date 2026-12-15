#include "NativeViewIndexOwner.hpp"
#include "SprtCtrlInf.hpp"
namespace th20 {
void SprtCtrlInf::select_view(std::int32_t value) {
    // The full pool layout is not yet unified; use its established view-index field.
    reinterpret_cast<NativeViewIndexOwner*>(this)->view_index_6c4 = value;
}
}
