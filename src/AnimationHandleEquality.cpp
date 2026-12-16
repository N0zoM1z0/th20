// SprtID word equality used by Player. Identical to the effect-handle
// equality at 0x00449430; whether the linker folded them is unknown.
#include "AnimationHandle.hpp"
namespace th20 {
bool SprtID::operator==(std::uint32_t input) const {
    return value == input;
}
}
