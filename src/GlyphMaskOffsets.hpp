#pragma once
#include <array>
#include <cstdint>
#include <memory_resource>
#include <vector>
namespace th20 {
// An (x, y) outline offset. The compositor reads both coordinates through
// std::array::operator[] (0x00414580), so this is a std::array rather than
// a two-field struct.
using GlyphMaskOffset = std::array<std::int32_t, 2>;
using GlyphMaskOffsets = std::pmr::vector<GlyphMaskOffset>;
static_assert(sizeof(GlyphMaskOffset)==8);
#if defined(_M_IX86)
static_assert(sizeof(GlyphMaskOffsets)==16);
#endif
}
