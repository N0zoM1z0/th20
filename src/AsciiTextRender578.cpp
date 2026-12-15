// Complete native ASCII renderer; ordinary unsigned strlen conversion.
// The 578-byte contribution retains five nonexact SSE operand bytes.
#include "NativeAsciiTextDrawView.hpp"
#include "AnimationTextFormat.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "LockRegistry.hpp"
#include <cstdarg>
#include <cstring>
#include <cstdint>
#include <functional>
#include <mutex>
namespace th20 {
extern const float font_glyph_advances[];
NativeTextDrawResult8 __cdecl SprtCtrlInf::draw_right_aligned_text(
 SprtInf* animation,
 std::int32_t layer,std::uint32_t color,std::int32_t font,
 std::int32_t align,std::int32_t mode,std::function<void()> callback,
 const char* format, ...)
{
    // The native stack reserves the four-word transform before the guard.
    NativeTextTransform4 transform;
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    float glyph_width=font_glyph_advances[font];
    char formatted[0x500];
    va_list args;
    va_start(args,format);
    format_text(formatted,format,args);
    va_end(args);
    SprtDataInf* sprite=animation->sprite_data();
    transform.field_a=animation->base.source_left;
    transform.field_b=animation->base.source_top;
    transform.field_c=animation->base.source_right;
    transform.field_d=animation->base.source_bottom;
    animation->base.flags.visibility_bits.visible = 1;
    auto shadow=static_cast<std::int32_t>((animation->base.flags.state_flags>>10)&1);
    std::int32_t x=static_cast<std::int32_t>(
        sprite->width -
        ((glyph_width*2.0f-1.0f) *
         static_cast<float>(std::strlen(formatted))) / 2.0f);
    auto* texture=this->texture_for_sprite(sprite->texture_id);
    return this->submit_text(
       texture,sprite,x,layer,color,formatted,
       shadow,font,align<<1,&transform,mode,callback);
}
}
