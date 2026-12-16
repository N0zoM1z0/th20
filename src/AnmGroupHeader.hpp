#pragma once
// ANM file group header.
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {
struct AnmGroupHeader {
    std::uint32_t signature;
    std::uint16_t sprite_count;
    std::uint16_t script_count;
    std::uint16_t unread_render_target_slot, texture_width, texture_height, texture_format;
    std::uint32_t embedded_name_offset;
    union { std::uint32_t texture_origin; struct { std::int16_t texture_x, texture_y; }; };
    std::uint32_t unread_memory_priority,embedded_texture_offset;
    // The group parser reads has_embedded_texture as a byte.
    std::uint8_t has_embedded_texture, embedded_flag_high_byte, high_resolution, resolution_flag_high_byte;
    std::uint32_t next_header_offset;
};
static_assert(sizeof(AnmGroupHeader)==0x28);
static_assert(offsetof(AnmGroupHeader,sprite_count)==4);
static_assert(offsetof(AnmGroupHeader,script_count)==6);
static_assert(offsetof(AnmGroupHeader,texture_width)==0x0a);
static_assert(offsetof(AnmGroupHeader,texture_height)==0x0c);
static_assert(offsetof(AnmGroupHeader,texture_format)==0x0e);
static_assert(offsetof(AnmGroupHeader,has_embedded_texture)==0x20);
static_assert(offsetof(AnmGroupHeader,next_header_offset)==0x24);
// The global at 0x005C0028 is the renderer, not a SprtGroupInf member.
}
