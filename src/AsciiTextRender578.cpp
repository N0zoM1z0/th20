// Complete native ASCII renderer; ordinary unsigned strlen conversion.
// The 578-byte contribution retains five nonexact SSE operand bytes.
#include "NativeAsciiTextDrawView.hpp"
#include "AnimationTextFormat.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "LockRegistry.hpp"
#include <cstdarg>
#include <cstring>
#include <cstdint>
#include <functional>
#include <mutex>
namespace th20 {
extern const float native_text_sizes_56c768[];
extern const float native_double_56c8d0;
extern const float native_one;
NativeTextDrawResult8 __cdecl NativeTextSubmitOwner::draw_44b020(
 Animation* animation,
 std::int32_t layer,std::uint32_t color,std::int32_t font,
 std::int32_t align,std::int32_t mode,std::function<void()> callback,
 const char* format, ...)
{
    // The native stack reserves the four-word transform before the guard.
    NativeTextTransform4 transform;
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    float glyph_width=native_text_sizes_56c768[font];
    char formatted[0x500];
    va_list args;
    va_start(args,format);
    format_text_447940(formatted,format,args);
    va_end(args);
    SpriteData* sprite=animation->sprite_data();
    transform.field_a=animation->base.field_3a8;
    transform.field_b=animation->base.field_3ac;
    transform.field_c=animation->base.field_3b0;
    transform.field_d=animation->base.field_3b4;
    animation->base.flags.bits_02.bit_10 = 1;
    auto shadow=static_cast<std::int32_t>((animation->base.flags.word_04>>10)&1);
    std::int32_t x=static_cast<std::int32_t>(
        sprite->extent_4c -
        ((glyph_width*native_double_56c8d0-native_one) *
         static_cast<float>(std::strlen(formatted))) / native_double_56c8d0);
    auto* texture=reinterpret_cast<AnimationQuadSubmitOwner*>(this)->texture_for_sprite(sprite->texture_id);
    return this->submit_text_44fff0(
       texture,sprite,x,layer,color,formatted,
       shadow,font,align<<1,&transform,mode,callback);
}
}
