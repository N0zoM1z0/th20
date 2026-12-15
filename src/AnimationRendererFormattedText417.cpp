// Original Renderer formatted sprite-text call. Format under lock slot nine,
// then submit using the live animation transform and a by-value callback.
#include "SprtCtrlInf.hpp"
#include "AnimationTextFormat.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "LockRegistry.hpp"
#include <cstdarg>
#include <functional>
#include <mutex>
#include <cstdint>

namespace th20 {
NativeTextDrawResult8 __cdecl SprtCtrlInf::draw_formatted_text(
    SprtInf* animation, std::int32_t layer, std::uint32_t color,
    std::int32_t font, std::int32_t horizontal, std::int32_t align,
    std::int32_t mode, std::function<void()> callback,
    const char* format, ...) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    char formatted[0x500];
    va_list arguments;
    va_start(arguments, format);
    format_text(formatted, format, arguments);
    va_end(arguments);
    SprtDataInf* sprite = animation->sprite_data();
    NativeTextTransform4 transform {
        animation->base.source_left, animation->base.source_top,
        animation->base.source_right, animation->base.source_bottom
    };
    animation->base.flags.visibility_bits.visible = 1;
    std::uint32_t bit10 = (animation->base.flags.state_flags >> 10) & 1;
    auto* texture = this->texture_for_sprite(sprite->texture_id);
    return submit_text(texture, sprite, horizontal << 1, layer, color,
        formatted, bit10, font, align << 1,
        &transform, mode, callback);
}
}
