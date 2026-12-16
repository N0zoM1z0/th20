// SprtID callback setter: resolves with the resident fallback, then sets the
// SprtInf callback field (0x00438A50).
#include "AnimationHandle.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtID::set_entry_callback_forward(AnimationEntryCallback callback) {
    SprtInf* receiver=resolve_or_resident();
    receiver->set_update_callback(callback);
}
}
