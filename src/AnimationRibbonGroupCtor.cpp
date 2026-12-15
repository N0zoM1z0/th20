// Ribbon SprtFuncBaseInf group constructor: three 0x3C0-byte segments, vtable,
// timer and a zeroed four-byte terminal field. The implicit destructor also
// produces the scalar deleting destructor.
#include "RibbonPolygonGroup.hpp"
namespace th20 {
EffectLineSparkInf::EffectLineSparkInf(SprtInf* owner)
    : SprtFuncBaseInf(owner), control_b48_float(0.0f), age(),
      resource_token_b5c(nullptr) {}
} // namespace th20
