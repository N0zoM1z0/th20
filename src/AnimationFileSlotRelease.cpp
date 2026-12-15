// RendererPool file-slot release for the std::array<SprtGroupInf*,42> at
// pool offset +0x06000730.
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void SprtCtrlInf::release_file_slot(std::int32_t index) {
    // The bounds check uses an empty if-branch rather than one combined
    // condition; the two forms compile to different jumps.
    if (index<0 || static_cast<std::uint32_t>(index)>=(&files)->size()) { } else {
      if ((&files)->at(index)!=nullptr) {
        (files)[index]->clear();
        process_allocator->release_file_entry(&(files)[index]);
        (files)[index]=nullptr;
        (files)[index]=nullptr;
      }
    }
}
}
