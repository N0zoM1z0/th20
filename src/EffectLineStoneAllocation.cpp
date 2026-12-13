#include "EffectLineStone.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
template EffectLineStoneInf* DiagnosticAllocator::allocate_object<EffectLineStoneInf, Animation*>(const char*, Animation*);
}
