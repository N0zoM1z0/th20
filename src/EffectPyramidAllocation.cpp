#include "EffectPyramid.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
template EffectPyramidInf* DiagnosticAllocator::allocate_object<EffectPyramidInf, SprtInf*>(const char*, SprtInf*);
}
