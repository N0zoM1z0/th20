// Native 150B diagnostic allocation for EffectMenuWindowInf. Like the ribbon
// group allocation, the C++17 /sdl build emits __autoclassinit2 before the
// constructor.
#include "EffectMenuWindow.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectMenuWindowInf* DiagnosticAllocator::allocate_object<
    EffectMenuWindowInf, Animation*>(const char*, Animation*);
} // namespace th20
