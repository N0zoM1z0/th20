#include "SprtCtrlInf.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include <cstdint>
#include <array>
#include <d3d9.h>

namespace th20 {

// Both original reset callbacks visit the same 42 file slots as the
// native file lookup and retirement methods, without freeing file storage.
void SprtCtrlInf::frame_lost() {
    for (auto& file : this->files) {
        if (file != nullptr) {
            for (std::int32_t index = 0; index < file->texture_count; ++index) {
                if ((file->textures[index].flags.bits & 3u) != 0 &&
                    file->textures[index].texture != nullptr) {
                    file->textures[index].texture->Release();
                    file->textures[index].texture = nullptr;
                }
            }
        }
    }
}

void SprtCtrlInf::frame_restored() {
    for (auto& file : this->files) {
        if (file != nullptr) {
            for (std::int32_t index = 0; index < file->texture_count; ++index) {
                switch (file->textures[index].flags.bits & 3u) {
                case 1:
                    this->create_render_target(
                        &file->textures[index],
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_width,
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_height);
                    break;
                case 2:
                    this->create_dynamic_texture(
                        &file->textures[index],
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_width,
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_height,
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_format);
                    break;
                }
            }
        }
    }
}
} // namespace th20
