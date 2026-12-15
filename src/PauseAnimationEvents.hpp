#pragma once

#include "AnimationHandleSetFlag0Recursive.hpp"

namespace th20 {

// The original wrappers take only an SprtID address in ECX.
void TH20_FASTCALL pause_child_event5(SprtID&& handle);
void TH20_FASTCALL pause_child_event6(SprtID&& handle);
void TH20_FASTCALL pause_menu_event3(SprtID& handle);

} // namespace th20
