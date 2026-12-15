#pragma once

#include "AnimationHandle.hpp"
#include <cstdint>

namespace th20 {
// Returns a 32-bit int, not bool. Resolving clears a stale handle.
std::int32_t __fastcall bullet_animation_handle_valid(SprtID& handle);
} // namespace th20
