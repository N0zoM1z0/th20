// EffectShortLineEffect3Inf allocation. The /sdl build clears the object with
// __autoclassinit2 before the constructor runs.
#include "EffectShortLine3.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectShortLineEffect3Inf* DiagnosticAllocator::allocate_object<
    EffectShortLineEffect3Inf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
