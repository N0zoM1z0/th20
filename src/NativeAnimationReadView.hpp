#pragma once

#include "Animation.hpp"

namespace th20 {

// Borrowed Animation receiver for the original alpha and vector accessors.
struct NativeAnimationReadView : Animation {
    std::uint8_t color_alpha_44c650() const;
    Vector3& vector_484_44cb00();
};
static_assert(sizeof(NativeAnimationReadView) == sizeof(Animation));

} // namespace th20
