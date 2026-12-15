#include "IntrusiveListAnimation.hpp"
// CORE/RECON-988: original whole 339B/106-i386 two-list Renderer retirement.
// Both loops invoke the same genuine whole-exact 308B AnimationPool retire.
#include "AnimationRendererStorage.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "IntrusiveLink.hpp"
namespace th20 {
void __fastcall retire_all_renderer_44a3a0(RendererGroup* renderer) {
    {
        IntrusiveList<SprtInf>* active=&renderer->main;
        IntrusiveIterator<SprtInf> iter=active->begin();
        IntrusiveIterator<SprtInf>* end=active->end();
        for(;iter.differs(end);iter.advance()) {
            auto* link=iter.get();
            SprtInf* value=link->node_access();
            current_animation_pool->release_animation(value);
        }
    }
    {
        IntrusiveList<SprtInf>* secondary=&renderer->secondary;
        IntrusiveIterator<SprtInf> iter=secondary->begin();
        IntrusiveIterator<SprtInf>* end=secondary->end();
        for(;iter.differs(end);iter.advance()) {
            auto* link=iter.get();
            SprtInf* value=link->node_access();
            current_animation_pool->release_animation(value);
        }
    }
}
}
