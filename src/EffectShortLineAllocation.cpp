#include "EffectShortLine.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
template EffectShortLineEffectInf* DiagnosticAllocator::allocate_object<EffectShortLineEffectInf, SprtInf*>(const char*, SprtInf*);
template EffectShortLineEffect2Inf* DiagnosticAllocator::allocate_object<EffectShortLineEffect2Inf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
