#pragma once
#include <cstdint>
namespace th20 {
struct SprtGroupTexInf;
// Non-owning native receiver: the actual Renderer class layout and ownership
// remain unresolved. The original two methods take ECX/this and stack args.
struct NativeRendererTextureOwner {
    std::int32_t create_dynamic_texture(
        SprtGroupTexInf* record, std::int32_t width, std::int32_t height, std::int32_t format);
    std::int32_t create_render_target(
        SprtGroupTexInf* record, std::int32_t width, std::int32_t height);
};
}
