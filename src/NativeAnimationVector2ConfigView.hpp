#pragma once
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
// Borrowed Animation receiver for secondary and UV scale controls.
// Animation::interpolate_scale_range owns the primary scale control.
struct NativeAnimationVector2ConfigView {
    void interpolate_secondary_scale_438db0(std::int32_t frames, std::int32_t curve,
                                            const Vector2& from, const Vector2& to);
    void interpolate_uv_scale_438e30(std::int32_t frames, std::int32_t curve,
                                    const Vector2& from, const Vector2& to);
};
}
