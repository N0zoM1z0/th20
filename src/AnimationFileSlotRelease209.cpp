// Original complete 209B RendererPool file-slot retirement of one
// std::array<SprtGroupInf*,42> at native pool offset +0x06000730.
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
#include "NativeFileClearAllocatorView.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void SprtCtrlInf::release_file_slot_44c430(std::int32_t index) {
    // The genuine original /Od lexical guard emits a short JL and JB plus
    // one unconditional JMP. Combining both branches into one expression
    // instead emits two 6-byte near conditional jumps (212B nonexact).
    if (index<0 || static_cast<std::uint32_t>(index)>=(&files)->size()) { } else {
      if ((&files)->at(index)!=nullptr) {
        (files)[index]->clear();
        process_allocator->release_file_entry_447330(&(files)[index]);
        (files)[index]=nullptr;
        (files)[index]=nullptr;
      }
    }
}
}
