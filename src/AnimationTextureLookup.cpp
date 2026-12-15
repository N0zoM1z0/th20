// Texture lookup by sprite id (0x00445A00): the high 24 bits (signed) pick
// the file slot, the low 8 bits the texture. The file array is accessed
// through the checked std::array::at, which the original calls.
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "GraphicsApi.hpp"
#include <array>
#include <cstdint>

namespace th20 {
#if defined(_M_IX86)
static_assert(sizeof(SprtGroupTexInf) == 0x18);
static_assert(offsetof(SprtGroupInf, textures) == 0x58);
#endif
IDirect3DBaseTexture9* SprtCtrlInf::texture_for_sprite(std::uint32_t id) {
    auto& files = this->files;
    return files.at(static_cast<std::int32_t>(id) >> 8)->textures[id & 0xffu].texture;
}
} // namespace th20
