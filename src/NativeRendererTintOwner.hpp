#pragma once

#include "AnimationRuntimeOwner.hpp"

namespace th20 {
// The pool-wide tint is shared by quad, mesh and shape drawing paths.
// The complete renderer layout is not yet unified.
struct NativeRendererTintOwner : AnimationPoolOwner {
    void set_draw_tint(std::uint32_t color);
};
}
