#pragma once
#include <windows.h>
#include <cstddef>
#include <cstdint>
namespace th20 {
// Native allocation is proven 0x124 bytes and the first observed resource
// members start at +0x100. The preceding 0x100 bytes are genuine allocated
// storage with unresolved glyph/render state, not invented padding or RTTI.
// NativeGlyphCanvasView is the borrowing interface for this same storage.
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
