#include "IntrusiveListAnimation.hpp"
// Entire original 230B staged Renderer Animation draw/owner counter loop.
// Original 5993B Animation draw remains separately NONEXACT.
#include "AnimationRendererStorage.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
#include <cstdint>
namespace th20 {
void __fastcall apply_renderer_staging_449fa0(RendererGroup* renderer) {
    IntrusiveList<Animation>* staged=&renderer->staging;
    IntrusiveIterator<Animation> iterator=staged->begin();
    IntrusiveIterator<Animation>* end=staged->end();
    for(;iterator.differs(end);iterator.advance()) {
        IntrusiveLink<Animation>* link=iterator.get();
        Animation* animation=link->node_access();
        current_animation_pool->draw(animation);
        static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d8=
            static_cast<AnimationRendererStorage*>(current_animation_pool)->field_d8+1u;
    }
}
}
