#include "IntrusiveListAnimation.hpp"
// Draws the staged Renderer SprtInf entries and counts them per owner.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
#include <cstdint>
namespace th20 {
void __fastcall apply_renderer_staging(RendererGroup* renderer) {
    IntrusiveList<SprtInf>* staged=&renderer->staging;
    IntrusiveIterator<SprtInf> iterator=staged->begin();
    IntrusiveIterator<SprtInf>* end=staged->end();
    for(;iterator.differs(end);iterator.advance()) {
        IntrusiveLink<SprtInf>* link=iterator.get();
        SprtInf* animation=link->node_access();
        current_animation_pool->draw(animation);
        current_animation_pool->staged_draw_count=
            current_animation_pool->staged_draw_count+1u;
    }
}
}
