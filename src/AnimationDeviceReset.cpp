#include "NativeAnimationResetHooksBase.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include "NativeRendererTextureCreate.hpp"
#include <array>
#include <d3d9.h>

namespace th20 {

// Both original reset callbacks visit the same 42 file slots as the
// native file lookup and retirement methods, without freeing file storage.
void NativeAnimationResetHooks::frame_lost_41dbe0() {
    for (auto& file : *reinterpret_cast<std::array<AnimationFile*, 42>*>(
             reinterpret_cast<std::uint8_t*>(this) + 0x06000730)) {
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

void NativeAnimationResetHooks::frame_restored_41d9f0() {
    for (auto& file : *reinterpret_cast<std::array<AnimationFile*, 42>*>(
             reinterpret_cast<std::uint8_t*>(this) + 0x06000730)) {
        if (file != nullptr) {
            for (std::int32_t index = 0; index < file->texture_count; ++index) {
                switch (file->textures[index].flags.bits & 3u) {
                case 1:
                    reinterpret_cast<NativeRendererTextureOwner*>(this)->create_render_target_44c150(
                        &file->textures[index],
                        reinterpret_cast<const NativeAnmGroupHeader*>(file->textures[index].header)->texture_width,
                        reinterpret_cast<const NativeAnmGroupHeader*>(file->textures[index].header)->texture_height);
                    break;
                case 2:
                    reinterpret_cast<NativeRendererTextureOwner*>(this)->create_dynamic_texture_44c0b0(
                        &file->textures[index],
                        reinterpret_cast<const NativeAnmGroupHeader*>(file->textures[index].header)->texture_width,
                        reinterpret_cast<const NativeAnmGroupHeader*>(file->textures[index].header)->texture_height,
                        reinterpret_cast<const NativeAnmGroupHeader*>(file->textures[index].header)->texture_format);
                    break;
                }
            }
        }
    }
}
} // namespace th20
