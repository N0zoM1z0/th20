#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

// Native remap selects one of five words for each of sixteen color records.
// The first remap word is also the signed availability sentinel. The
// emission/cancel and graze paths independently identify words three/four.
struct BulletColorStyle {
    enum Word : std::size_t {
        first_remap_index = 0,
        cancel_script_index = 3,
        graze_color_index = 4,
    };
    std::uint32_t words[5];
};

// Style cancellation policies select scripts and, for some types, graze colors.
// Consumers intentionally implement different subsets of these policies.
enum class BulletCancelBehavior : std::uint32_t {
    color_index_pair = 0,
    per_color_script = 1,
    no_cancel_script = 2,
    fixed_blue_cancel = 3,
    fixed_red_cancel = 4,
    fixed_magenta_cancel = 5,
    color_entry_script = 6,
    fixed_red_large_cancel = 7,
    fixed_magenta_large_cancel = 8,
    fixed_blue_large_cancel = 9,
    fixed_yellow_large_cancel = 10,
};
static_assert(sizeof(BulletCancelBehavior) == sizeof(std::uint32_t));

struct BulletStyle {
    std::uint32_t script;
    BulletColorStyle colors[16];
    float radius;
    std::uint32_t draw_group;
    BulletCancelBehavior cancel_type;
    std::uint32_t unread_style_parameter;
    std::uint32_t child_script;
};

static_assert(sizeof(BulletColorStyle) == 20);
static_assert(sizeof(BulletStyle) == 0x158);
static_assert(offsetof(BulletStyle, colors) == 4);
static_assert(offsetof(BulletStyle, radius) == 0x144);
static_assert(offsetof(BulletStyle, cancel_type) == 0x14c);
static_assert(offsetof(BulletStyle, child_script) == 0x154);

// Writable BSS array dynamically initialized in BulletStyleData.cpp.
// Original startup 0x00401280 materializes its fifty style records.
extern BulletStyle bullet_styles[50];
// Valid type indices are0..49, matching the original unchecked array access.
float bullet_radius(std::int32_t type);
BulletStyle* bullet_style(std::int32_t type);
// Independent original 18B type/script lookup at native 0x004856C0,
// called from original Bullet emitter at 0x00482297 (before file load).
std::int32_t type_to_script(std::int32_t type);

} // namespace th20
