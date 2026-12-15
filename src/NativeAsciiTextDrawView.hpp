#pragma once
#include <cstdint>
#include <functional>
struct IDirect3DBaseTexture9;
namespace th20 {
class SprtInf;
struct SprtDataInf;
// Both value words are currently opaque. Native 578B/294B callers establish
// an eight-byte returned object, not its complete semantic field names.
struct NativeTextDrawResult8 {
    std::uint32_t first, second;
};
// Original caller copies four genuine SprtInf+0x3A8..+0x3B4 words.
struct NativeTextTransform4 {
    std::int32_t field_a, field_b, field_c, field_d;
};
// This is a borrowed Renderer/AnimationPool ABI. The format method is a
// variadic __cdecl MEMBER, so its 'this' is passed on the stack, before
// the implicit 8B return buffer; submit is ordinary __thiscall (this ECX).
#if defined(_M_IX86)
static_assert(sizeof(NativeTextDrawResult8)==8);
static_assert(sizeof(NativeTextTransform4)==16);
#endif
}
