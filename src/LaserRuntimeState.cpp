#include "LaserRuntimeState.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

LaserHitDataInf::LaserHitDataInf() noexcept
    : vector_00(), vector_0c(), vector_18(), field_20(0.0f), field_24(0.0f),
      field_28(0.0f), field_2c(0.0f), field_30(nullptr), field_34(0), flags{} {}

template LaserHitDataInf* DiagnosticAllocator::allocate_object<LaserHitDataInf>(const char*);

} // namespace th20
