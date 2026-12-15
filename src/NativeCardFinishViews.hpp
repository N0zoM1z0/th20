#pragma once
// Non-owning native UI, play-state and record-owner views for CardInf::finish_spell.
// Only the observed member offsets and call ABIs are assumed; the UI owner
// and achievement subsystem layouts remain under investigation.
#include "NativeCardSpellViews.hpp"
#include <cstdint>
namespace th20 {
struct SprtID;
void __fastcall cancel_animation_handle(const SprtID& handle);
}
