#pragma once

#include "Animation.hpp"

namespace th20 {

// Borrowed SprtInf receiver for the original alpha and vector accessors.
struct NativeAnimationReadView : SprtInf {
    std::uint8_t color_alpha_44c650() const;
    FVector& vector_484_44cb00();
};
static_assert(sizeof(NativeAnimationReadView) == sizeof(SprtInf));

} // namespace th20
