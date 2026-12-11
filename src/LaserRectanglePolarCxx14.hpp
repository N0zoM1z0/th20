#pragma once

namespace th20 {
// Legacy evaluation order for the initial half-step in rectangle sampling.
// The explicit Vector3 instantiation is imported by the focused LTCG build.
template<class Vector>
__forceinline void __fastcall set_rectangle_sample_step(
    Vector& output, const float& angle, const float& direction);
}
