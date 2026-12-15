// Original 156B polygon group diagnostic allocation factory, C++17 profile.
// The real pointer-bearing class tag naturally triggers MSVC /sdl auto-clear,
// while std::forward<SprtInf*> retains the original native E8 helper.
#include "NativePolygonMotionGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectLineSpark2Inf* DiagnosticAllocator::allocate_object<
    EffectLineSpark2Inf, SprtInf*>(const char*, SprtInf*);
} // namespace th20
