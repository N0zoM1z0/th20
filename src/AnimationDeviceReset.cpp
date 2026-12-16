#include "AnimationProtocol.hpp"
#include "MenuProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "AnmGroupHeader.hpp"
#include <cstdint>
#include <array>
#include <d3d9.h>

namespace th20 {

// Both device-reset callbacks visit the 42 file slots, like the file lookup
// and retirement methods, without freeing file storage.
void SprtCtrlInf::frame_lost() {
    for (auto& file : this->files) {
        if (file != nullptr) {
            for (std::int32_t index = 0; index < file->texture_count; ++index) {
                if ((file->textures[index].flags.bits & texture_record_flag::kind) != 0 &&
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
                switch (file->textures[index].flags.bits & texture_record_flag::kind) {
                case anm_texture_kind::render_target:
                    this->create_render_target(
                        &file->textures[index],
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_width,
                        reinterpret_cast<const AnmGroupHeader*>(file->textures[index].header)->texture_height);
                    break;
                case anm_texture_kind::dynamic_texture:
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
