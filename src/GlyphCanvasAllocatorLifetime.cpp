// GDI glyph canvas destruction. The destructor releases the canvas GDI
// resources; the allocator then locks slot 1 and deletes the object.
#include "AflDIB.hpp"
#include "AflDIB.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
AflDIB::~AflDIB() {
    this->release_gdi_surface();
}
// The canvas has its own instantiation of the allocator's release template.
template void DiagnosticAllocator::release_object<AflDIB>(AflDIB*);
}
