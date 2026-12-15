// Polygon group diagnostic allocation factory, compiled as C++17. The class
// holds pointers, so /sdl zero-initializes it; std::forward<SprtInf*> stays
// an out-of-line helper call.
#include "PolygonMotionGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectLineSpark2Inf* DiagnosticAllocator::allocate_object<
    EffectLineSpark2Inf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
