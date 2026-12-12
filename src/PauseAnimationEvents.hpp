#pragma once

#include "AnimationHandleSetFlag0Recursive.hpp"

namespace th20 {

// The original wrappers take only an AnimationHandle address in ECX.
void TH20_FASTCALL pause_child_event5(AnimationHandle&& handle);
void TH20_FASTCALL pause_child_event6(AnimationHandle&& handle);
void TH20_FASTCALL pause_menu_event3(AnimationHandle& handle);

} // namespace th20
