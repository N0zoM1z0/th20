// EffectMenuWindowInf allocation. The /sdl build clears the object with
// __autoclassinit2 before the constructor runs.
#include "EffectMenuWindow.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectMenuWindowInf* DiagnosticAllocator::allocate_object<
    EffectMenuWindowInf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
