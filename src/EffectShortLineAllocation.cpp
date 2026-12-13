#include "EffectShortLine.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
template EffectShortLineEffectInf* DiagnosticAllocator::allocate_object<EffectShortLineEffectInf, Animation*>(const char*, Animation*);
template EffectShortLineEffect2Inf* DiagnosticAllocator::allocate_object<EffectShortLineEffect2Inf, Animation*>(const char*, Animation*);
} // namespace th20
