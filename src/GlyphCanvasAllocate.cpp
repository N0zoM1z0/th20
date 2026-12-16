// Allocation of the 0x124-byte GDI glyph canvas (AflDIB) through the
// diagnostic allocator.
#include "AflDIB.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template AflDIB* DiagnosticAllocator::allocate_object<AflDIB>(const char*);
}
