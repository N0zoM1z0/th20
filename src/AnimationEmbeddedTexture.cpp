#include "MenuProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "WindowState.hpp"
#include "AnmGroupHeader.hpp"
#include "Graphics.hpp"
#include <d3dx9tex.h>

namespace th20 {

// Embedded THTX header, followed immediately by the compressed image bytes.
struct EmbeddedTextureHeader {
    std::uint32_t signature;
    std::uint16_t reserved, format;
    std::int16_t width, height;
    std::uint32_t size;
};
static_assert(sizeof(EmbeddedTextureHeader) == 16);

extern const std::uint32_t texture_byte_sizes[9];

std::int32_t SprtCtrlInf::create_embedded_texture(
    SprtGroupTexInf* record, const EmbeddedTextureHeader* embedded,
    std::int32_t format, std::int32_t width, std::int32_t height) {
    IDirect3DSurface9* surface = nullptr;
    format = select_texture_format(format);
    record->flags.bits &= ~texture_record_flag::kind;
    const EmbeddedTextureHeader* header = embedded;
    RECT source{0, 0, header->width, header->height};
    RECT destination{0, 0, header->width, header->height};
    if (reinterpret_cast<const AnmGroupHeader*>(record->header)->high_resolution &&
        2.0f > window_state.scale) {
        destination.right = static_cast<LONG>(destination.right * window_state.scale * 0.5f);
        destination.bottom = static_cast<LONG>(destination.bottom * window_state.scale * 0.5f);
        width = static_cast<int>(width * window_state.scale * 0.5f);
        height = static_cast<int>(height * window_state.scale * 0.5f);
    }
    if (D3DXCreateTexture(process_graphics.get_device(), width, height, 1, 0,
                          texture_api_formats[format], D3DPOOL_MANAGED, &record->texture) != D3D_OK)
        goto failed;
    {
        record->texture->GetSurfaceLevel(0, &surface);
        D3DXIMAGE_INFO info;
        D3DXLoadSurfaceFromFileInMemory(surface, nullptr, &destination, embedded + 1, header->size,
            nullptr, reinterpret_cast<const AnmGroupHeader*>(record->header)->high_resolution &&
            2.0f > window_state.scale ? 0x30004 : D3DX_FILTER_NONE,
            0, &info);
        record->bytes_per_pixel = texture_byte_sizes[format];
        if (surface) {
            surface->Release();
            surface = nullptr;
        }
        return width * height * texture_byte_sizes[format];
    }
failed:
    if (surface) {
        surface->Release();
        surface = nullptr;
    }
    return -1;
}

std::int32_t SprtCtrlInf::refresh_texture(
    SprtGroupTexInf* record, const std::uint8_t* bytes, std::uint32_t size,
    std::int32_t format, std::int32_t, std::int32_t embedded) {
    format = select_texture_format(format);
    record->external_size = size;
    record->flags.bits &= ~texture_record_flag::kind;
    IDirect3DSurface9* surface = nullptr;
    record->texture->GetSurfaceLevel(0, &surface);
    if (!embedded) {
        D3DXLoadSurfaceFromFileInMemory(surface, nullptr, nullptr, bytes, size, nullptr,
                                       D3DX_FILTER_NONE, 0, nullptr);
    } else {
        const auto* header = reinterpret_cast<const AnmGroupHeader*>(bytes);
        const auto* texture = reinterpret_cast<const EmbeddedTextureHeader*>(bytes + header->embedded_texture_offset);
        RECT source{0, 0, texture->width, texture->height};
        D3DXLoadSurfaceFromFileInMemory(surface, nullptr, nullptr,
            bytes + header->embedded_texture_offset + sizeof(EmbeddedTextureHeader), size,
            nullptr, D3DX_FILTER_NONE, 0, nullptr);
    }
    {
        surface->Release();
    }
    finalize_uploaded_texture(record->texture);
    record->bytes_per_pixel = texture_byte_sizes[format];
    return 0;
}
} // namespace th20
