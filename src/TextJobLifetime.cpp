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

// The default PMR string constructor is shared by AnimationFile and TextJob.
// Emit its EH-enabled SDK contribution in the lifetime translation unit.
template std::basic_string<char, std::char_traits<char>,
                           std::pmr::polymorphic_allocator<char>>::basic_string() noexcept;
