#pragma once
// Declarations used by CardInf::finish_spell.
#include <cstdint>
namespace th20 {
struct SprtID;
void __fastcall cancel_animation_handle(const SprtID& handle);
}
