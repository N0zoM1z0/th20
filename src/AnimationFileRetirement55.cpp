#include "NativeFileClearPoolView.hpp"
#include <array>

namespace th20 {

void NativeFileClearPoolView::retire_file_animations(
    std::int32_t index, char preserve_flag1) {
    auto& files = *reinterpret_cast<std::array<AnimationFile*, 42>*>(
        reinterpret_cast<std::uint8_t*>(this) + 0x06000730);
    detach_file_44fd30(files[index], preserve_flag1);
}

} // namespace th20
