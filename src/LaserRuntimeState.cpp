#include "LaserRuntimeState.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

LaserHitDataInf::LaserHitDataInf() noexcept
    : center(), unread_vector(), size(), unread_scalar(0.0f), angle(0.0f),
      motion_direction(0.0f), speed(0.0f), unread_pointer(nullptr), unread_word(0), flags{} {}

template LaserHitDataInf* DiagnosticAllocator::allocate_object<LaserHitDataInf>(const char*);

} // namespace th20
