#include "TextJob.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

TextJob::~TextJob() noexcept {
    link.detach();
}

template TextJob* DiagnosticAllocator::allocate_object<TextJob>(const char*);
template void DiagnosticAllocator::release_object<TextJob>(TextJob*);
template void DiagnosticAllocator::release_referenced_object<TextJob>(TextJob* const&);
} // namespace th20
