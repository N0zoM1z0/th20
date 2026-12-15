// Ribbon group diagnostic allocation factory. The 0xB60-byte polymorphic
// class holds pointers, so C++17 /sdl zero-initializes it before the
// constructor runs.
#include "RibbonPolygonGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectLineSparkInf* DiagnosticAllocator::allocate_object<
    EffectLineSparkInf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
