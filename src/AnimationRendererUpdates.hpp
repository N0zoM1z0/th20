#include "IntrusiveListAnimation.hpp"
#pragma once
// Renderer two-pass animation list updates and their wrappers.
#include "SprtCtrlInf.hpp"
#include "IntrusiveLink.hpp"
namespace th20 {
class SprtInf;
struct RendererGroup;
void __fastcall animation_list_update(IntrusiveList<SprtInf>* list);
int __fastcall animation_renderer_update(SprtCtrlInf* pool);
int __cdecl animation_renderer_update_if_running(SprtCtrlInf* pool);
void __fastcall animation_list_update_secondary(RendererGroup* renderer);
int __fastcall animation_renderer_update_secondary(SprtCtrlInf* pool);
}
