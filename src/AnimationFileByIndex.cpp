// Renderer animation-file lookup in the 42-entry pointer array at +0x06000730.
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include <array>
#include <cstdint>
namespace th20 {
SprtGroupInf* SprtCtrlInf::file_by_index(std::int32_t index) {
    auto& loaded=this->files;
    return loaded[index];
}
}
