#include "PauseAnimationEvents.hpp"
#include "AnimationHandle.hpp"

namespace th20 {

void TH20_FASTCALL pause_child_event5(SprtID&& handle) {
    handle.interrupt(5);
}

void TH20_FASTCALL pause_child_event6(SprtID&& handle) {
    handle.interrupt(6);
}

void TH20_FASTCALL pause_menu_event3(SprtID& handle) {
    handle.update_descendants_event_44f0d0(3);
}

} // namespace th20
