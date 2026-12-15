#pragma once
#include <windows.h>
#include <cstddef>
#include <cstdint>
namespace th20 {
struct GlyphPixelFormat;
// GDI glyph canvas, 0x124 bytes. The first 0x100 bytes are allocated but
// their contents are unknown.
class AflDIB {
public:
    std::uint8_t unread_leading_storage[0x100];
    std::int32_t format, width, height, byte_count, stride;
    HDC device_context;
    HGDIOBJ previous_object;
    HBITMAP bitmap;
    void* pixel_bytes;
    AflDIB() noexcept;
    ~AflDIB();
    bool release_gdi_surface();
    const GlyphPixelFormat* find_pixel_format(std::int32_t format);
    bool create_gdi_surface(std::int32_t width, std::int32_t height,
                                   std::int32_t pixel_format);
    bool ensure_format(std::int32_t width, std::int32_t height,
                              std::int32_t pixel_format);
    void* canvas_dc() const;
    std::uint8_t* bitmap_pixels() const;
    std::int32_t pixel_stride() const;
    // Width at +0x104.
    std::int32_t canvas_width() const;
    // The fourth parameter is unused.
    bool invert_alpha(std::int32_t rows, std::int32_t start,
                             std::int32_t span, std::int32_t unused_flag);
    // Draws the glyph outline (shadow) around the rendered text.
    bool composite_glyph_mask(std::int32_t rows, std::int32_t start,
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
