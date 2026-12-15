#pragma once
#include "NativeGlyphCanvasStorage.hpp"
#include "NativeAsciiTextDrawView.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <functional>
namespace th20 {
// Canonical, genuine 0x58-byte queued glyph render closure, shared by the
// whole-exact 132B capture, 23B destructor and 360B D3D9 upload operator.
// The +0x04 word is a D3D texture COM pointer, NOT the earlier color guess;
// +0x28 is a pointer to the completion byte, NOT an integer render mode.
// +0x2C is real storage but is not written by the original constructor.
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
