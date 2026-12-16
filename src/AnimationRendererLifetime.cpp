#include "SprtCtrlInf.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template SprtCtrlInf* DiagnosticAllocator::allocate_object<SprtCtrlInf>(const char*);
template void DiagnosticAllocator::release_object<SprtCtrlInf>(SprtCtrlInf*);

} // namespace th20
