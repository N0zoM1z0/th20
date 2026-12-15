#include "IntrusiveListAnimation.hpp"
#pragma once
// Both 150B/164B wrappers and their complete 508B/511B Renderer
// two-pass update callees are WHOLE STRICT EXACT under the original
// SprtInf-only class-key /sdl ABI. See CORE/RECON-1110.
#include "SprtCtrlInf.hpp"
#include "IntrusiveLink.hpp"
namespace th20 {
class SprtInf;
struct RendererGroup;
void __fastcall animation_list_update_449870(IntrusiveList<SprtInf>* list);
int __fastcall animation_renderer_update_4497d0(SprtCtrlInf* pool);
int __cdecl animation_renderer_update_if_running_450880(SprtCtrlInf* pool);
void __fastcall animation_list_update_secondary_449b20(RendererGroup* renderer);
int __fastcall animation_renderer_update_secondary_449a70(SprtCtrlInf* pool);
}
