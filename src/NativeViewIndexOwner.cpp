#include "NativeViewIndexOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
namespace th20 {
void AnimationPoolOwner::select_view(std::int32_t value) {
    // The full pool layout is not yet unified; use its established view-index field.
    reinterpret_cast<NativeViewIndexOwner*>(this)->view_index_6c4 = value;
}
}
