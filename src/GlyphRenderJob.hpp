#pragma once
#include "AflDIB.hpp"
#include "TextTypes.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <functional>
namespace th20 {
// Queued glyph render job (0x58 bytes): uploads a glyph canvas to
// target_texture and then sets *completion_flag. The constructor leaves
// padding_before_callback unwritten.
struct GlyphRenderJob {
    AflDIB* canvas;
    IDirect3DBaseTexture9* target_texture;
    TextRect geometry;
    TextRect texture_region;
    std::uint8_t* completion_flag;
    std::uint32_t padding_before_callback;
    std::function<void()> callback;
    GlyphRenderJob(AflDIB* source,
                         IDirect3DBaseTexture9* const& texture_value,
                         const TextRect& geometry_value,
                         const TextRect& texture_value_region,
                         std::uint8_t* const& completion_value,
                         const std::function<void()>& task)
        : canvas(source),target_texture(texture_value),geometry(geometry_value),
          texture_region(texture_value_region),completion_flag(completion_value),
          callback(task) {}
    void operator()() const;
};
#if defined(_M_IX86)
static_assert(sizeof(GlyphRenderJob)==0x58);
static_assert(offsetof(GlyphRenderJob,target_texture)==0x04);
static_assert(offsetof(GlyphRenderJob,geometry)==0x08);
static_assert(offsetof(GlyphRenderJob,texture_region)==0x18);
static_assert(offsetof(GlyphRenderJob,completion_flag)==0x28);
static_assert(offsetof(GlyphRenderJob,callback)==0x30);
#endif
}
