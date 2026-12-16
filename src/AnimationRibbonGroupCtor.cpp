// Ribbon SprtFuncBaseInf group constructor: three 0x3C0-byte segments, vtable,
// timer and a zeroed four-byte terminal field. The implicit destructor also
// produces the scalar deleting destructor.
#include "RibbonPolygonGroup.hpp"
namespace th20 {
EffectLineSparkInf::EffectLineSparkInf(SprtInf* owner)
    : SprtFuncBaseInf(owner), length_float(0.0f), age(),
      unread_effect_token(nullptr) {}
} // namespace th20
