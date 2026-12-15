#pragma once
#include <windows.h>
#include <cstddef>
#include <cstdint>
namespace th20 {
struct NativeGlyphPixelFormat;
// Native allocation is proven 0x124 bytes and the first observed resource
// members start at +0x100. The preceding 0x100 bytes are genuine allocated
// storage with unresolved glyph/render state, not invented padding or RTTI.
class AflDIB {
public:
    std::uint8_t unresolved_glyph_state_00[0x100];
    std::int32_t format, width, height, byte_count, stride;
    HDC device_context;
    HGDIOBJ previous_object;
    HBITMAP bitmap;
    void* pixel_bytes;
    AflDIB() noexcept;
    // Original nonvirtual game-owned dtor; scalar delete wrapper and
    // std::destroy_at exist as distinct physical native heads.
    ~AflDIB();
    // Original 681B bitmap/DC creator is source-present, but not exact.
    bool release_surface_416360();
    const NativeGlyphPixelFormat* pixel_format_415640(std::int32_t format);
    bool create_gdi_surface_415120(std::int32_t width, std::int32_t height,
                                   std::int32_t pixel_format);
    bool ensure_format_4153d0(std::int32_t width, std::int32_t height,
                              std::int32_t pixel_format);
    // Three distinct native 20-byte accessors observed directly in the
    // original 2,227B text core /2,245B glyph compositor call graph.
    void* device_context_415620() const;
    std::uint8_t* bitmap_pixels_4156a0() const;
    std::int32_t pixel_stride_4156c0() const;
    // Original glyph compositor reads this width four times from +0x104.
    std::int32_t canvas_width_415800() const;
    // Native caller passes four stack words and the method returns bool;
    // the observed fourth parameter currently has no identified use.
    bool invert_alpha_417ab0(std::int32_t rows, std::int32_t start,
                             std::int32_t span, std::int32_t unused_flag);
    // Real original 2,245B glyph shadow/outline compositing Boss.
    // Its full source is maintained separately; the exact body is open.
    bool composite_glyph_mask_416420(std::int32_t rows, std::int32_t start,
                                     std::int32_t end, std::uint32_t color,
                                     float radius);
};
#if defined(_M_IX86)
static_assert(sizeof(AflDIB)==0x124);
static_assert(offsetof(AflDIB,format)==0x100);
static_assert(offsetof(AflDIB,byte_count)==0x10C);
static_assert(offsetof(AflDIB,stride)==0x110);
static_assert(offsetof(AflDIB,device_context)==0x114);
static_assert(offsetof(AflDIB,previous_object)==0x118);
static_assert(offsetof(AflDIB,bitmap)==0x11C);
static_assert(offsetof(AflDIB,pixel_bytes)==0x120);
#endif
}
