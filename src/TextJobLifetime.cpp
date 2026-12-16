#include "TextJob.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

JapaneseStrInf::~JapaneseStrInf() noexcept {
    link.detach();
}

template JapaneseStrInf* DiagnosticAllocator::allocate_object<JapaneseStrInf>(const char*);
template void DiagnosticAllocator::release_object<JapaneseStrInf>(JapaneseStrInf*);
template void DiagnosticAllocator::release_referenced_object<JapaneseStrInf>(JapaneseStrInf* const&);
} // namespace th20

// The default PMR string constructor is shared by SprtGroupInf and JapaneseStrInf.
// Emit its EH-enabled SDK contribution in the lifetime translation unit.
template std::basic_string<char, std::char_traits<char>,
                           std::pmr::polymorphic_allocator<char>>::basic_string() noexcept;
