#include "IntrusiveListAnimation.hpp"
// Retires the animations of both Renderer lists through the AnimationPool
// release.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
namespace th20 {
void __fastcall retire_all_renderer(RendererGroup* renderer) {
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
