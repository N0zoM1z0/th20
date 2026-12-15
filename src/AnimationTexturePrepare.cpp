// Bind the texture state for an animation (0x00445BA0).
#include "SprtCtrlInf.hpp"
namespace th20 {
void SprtCtrlInf::prepare_texture_states(SprtInf* animation) {
    bind_native_texture_state(animation);
}
} // namespace th20
