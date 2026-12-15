#pragma once
#include <cstdint>
#include <functional>
struct IDirect3DBaseTexture9;
namespace th20 {
class SprtInf;
struct SprtDataInf;
// Pixel size of rendered text (the GDI SIZE of the text extent), returned
// in EDX:EAX.
struct TextExtent {
    std::uint32_t width, height;
};
// Source rectangle of a text sprite (SprtInf source_left..source_bottom).
struct TextRect {
    std::int32_t left, top, right, bottom;
};
#if defined(_M_IX86)
static_assert(sizeof(TextExtent)==8);
static_assert(sizeof(TextRect)==16);
#endif
}
