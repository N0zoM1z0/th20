#pragma once
#include "AnimationHandle.hpp"

namespace th20 {
// Native rebind takes the four-byte handle as its receiver.
struct NativeAnimationHandleRefreshView {
    AnimationHandle handle;
    void rebind_animation_44bcd0(std::int32_t script);
};
static_assert(sizeof(NativeAnimationHandleRefreshView) == sizeof(AnimationHandle));
}
