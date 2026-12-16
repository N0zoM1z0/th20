#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
// Secondary Renderer animation update, with the same deferred retirement.
// It walks the list with an iterator and releases retired subtrees in two phases.
#include "AnimationRendererUpdates.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"

namespace th20 {
void __fastcall animation_list_update_secondary(RendererGroup* renderer) {
    IntrusiveList<SprtInf> pending{};
    pending.reset(nullptr);
    {
        IntrusiveList<SprtInf>* active = &renderer->secondary;
        IntrusiveIterator<SprtInf> iterator = active->begin();
        IntrusiveIterator<SprtInf>* end = active->end();
        for (; iterator.differs(end); iterator.advance()) {
            IntrusiveLink<SprtInf>* link = iterator.get();
            link->node_access()->unread_cleared_word = 0;
            link->node_access()->release_guard = 0;
            if (link->node_access()->retirement_state == anm_retirement_state::marked) {
                current_animation_pool
                    ->queue_retired_animation(link->node_access(), &pending);
            } else if (link->node_access()->retirement_state == anm_retirement_state::alive) {
                if (link->node_access()->update() != 0) {
                    current_animation_pool
                        ->queue_retired_animation(link->node_access(), &pending);
                }
            }
        }
    }
    {
        IntrusiveList<SprtInf>* retired = &pending;
        IntrusiveIterator<SprtInf> iterator = retired->begin();
        IntrusiveIterator<SprtInf>* end = retired->end();
        for (; iterator.differs(end); iterator.advance()) {
            IntrusiveLink<SprtInf>* link = iterator.get();
            current_animation_pool->release_animation(link->node_access());
        }
    }
}
}
