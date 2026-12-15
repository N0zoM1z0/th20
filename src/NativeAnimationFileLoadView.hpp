#pragma once
// Borrowed game SprtGroupInf: no independent Renderer or SprtGroupInf
// instance. The physical 0x70B owner is already defined by SprtGroupInf.
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {
struct NativeAnmGroupHeader {
    std::uint32_t signature;
    std::uint16_t sprite_count;
    std::uint16_t script_count;
    std::uint16_t unread_render_target_slot, texture_width, texture_height, texture_format;
    std::uint32_t embedded_name_offset;
    union { std::uint32_t texture_origin; struct { std::int16_t texture_x, texture_y; }; };
    std::uint32_t unread_memory_priority,embedded_texture_offset;
    // Original per-group parser makes a BYTE read at header+0x20.
    // The earlier uint32 field was a decompiler-induced width mistake.
    std::uint8_t has_embedded_texture, embedded_flag_high_byte, high_resolution, resolution_flag_high_byte;
    std::uint32_t next_header_offset;
};
static_assert(sizeof(NativeAnmGroupHeader)==0x28);
static_assert(offsetof(NativeAnmGroupHeader,sprite_count)==4);
static_assert(offsetof(NativeAnmGroupHeader,script_count)==6);
static_assert(offsetof(NativeAnmGroupHeader,texture_width)==0x0a);
static_assert(offsetof(NativeAnmGroupHeader,texture_height)==0x0c);
static_assert(offsetof(NativeAnmGroupHeader,texture_format)==0x0e);
static_assert(offsetof(NativeAnmGroupHeader,has_embedded_texture)==0x20);
static_assert(offsetof(NativeAnmGroupHeader,next_header_offset)==0x24);
// The original game global 0x005C0028 is the Renderer manager, not
// an extra member in SprtGroupInf. Original 1022B parent has
// a genuine PE HIGHLOW +0x32E to this manager before 336B group parse.
}
