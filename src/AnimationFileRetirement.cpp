#include "SprtCtrlInf.hpp"
#include <array>

namespace th20 {

void SprtCtrlInf::retire_file_animations(
    std::int32_t index, char preserve_flag1) {
    auto& files = this->files;
    detach_file(files[index], preserve_flag1);
}

} // namespace th20
