// Folded float zero-bits predicate used by the float fill_n.
// This tests the object representation, not floating-point equality: -0.0f
// must stay distinguishable from +0.0f, as in a memcmp.
#include <cstring>
namespace th20 {
bool __cdecl particle_float_is_zero(const float* input) {
    float zero = 0.0f;
    return std::memcmp(input, &zero, sizeof(float)) == 0;
}
}
