// Complete original centered Renderer text path; current natural
// C++20 source remains NONEXACT in the SSE width/offset expression.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationTextFormat.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "LockRegistry.hpp"
#include <cstdarg>
#include <cstring>
#include <cstdint>
#include <functional>
#include <mutex>

namespace th20 {
extern const float font_glyph_advances[];

NativeTextDrawResult8 __cdecl SprtCtrlInf::draw_centered_text(
    SprtInf* animation, std::int32_t layer, std::uint32_t color,
    std::int32_t font, std::int32_t align, std::int32_t mode,
    std::function<void()> callback, const char* format, ...) {
    NativeTextTransform4 transform;
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    float glyph_width = font_glyph_advances[font];
    char formatted[0x500];
    va_list arguments;
    va_start(arguments, format);
    format_text(formatted, format, arguments);
    va_end(arguments);
    SprtDataInf* sprite = animation->sprite_data();
    transform.field_a = animation->base.source_left;
    transform.field_b = animation->base.source_top;
    transform.field_c = animation->base.source_right;
    transform.field_d = animation->base.source_bottom;
    animation->base.flags.visibility_bits.visible = 1;
    std::uint32_t bit10 = (animation->base.flags.state_flags >> 10) & 1;
    std::int32_t offset = static_cast<std::int32_t>(
        sprite->width / 2.0f -
        ((static_cast<float>(std::strlen(formatted)) *
          (glyph_width * 2.0f - constants::one)) / 4.0f));
    auto* texture = this->texture_for_sprite(sprite->texture_id);
    return submit_text(texture, sprite, offset, layer, color,
        formatted, bit10, font, align << 1,
        &transform, mode, callback);
}
}
