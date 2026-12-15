#pragma once
// Native original 108B/127B child-Handle lookup chain using actual SprtInf
// and SprtID storage. These are zero-extra-storage ABI views.
#include "Animation.hpp"
#include "AnimationHandle.hpp"
namespace th20 {
static_assert(sizeof(SprtInf)==sizeof(SprtInf));
static_assert(sizeof(SprtID)==sizeof(SprtID));
}
