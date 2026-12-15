#include "NativeRibbonSoloGroup.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template EffectFanSparkInf* DiagnosticAllocator::allocate_object<
    EffectFanSparkInf, SprtInf*>(const char*, SprtInf*);
}
