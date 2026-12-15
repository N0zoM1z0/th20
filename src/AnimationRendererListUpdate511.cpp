#include "IntrusiveListAnimation.hpp"
// Secondary Renderer animation update, sharing the native deferred-retirement protocol.
// The source follows the complete native iterator and two-phase release path.
#include "NativeAnimationRendererUpdate.hpp"
#include "AnimationRendererStorage.hpp"
#include "NativeAnimationRetirePoolView.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"

namespace th20 {
void __fastcall animation_list_update_secondary_449b20(RendererGroup* renderer) {
    IntrusiveList<SprtInf> pending{};
    pending.reset(nullptr);
    {
        IntrusiveList<SprtInf>* active = &renderer->secondary;
        IntrusiveIterator<SprtInf> iterator = active->begin();
        IntrusiveIterator<SprtInf>* end = active->end();
        for (; iterator.differs(end); iterator.advance()) {
            IntrusiveLink<SprtInf>* link = iterator.get();
            link->node_access()->field_554 = 0;
            link->node_access()->field_550 = 0;
            if (link->node_access()->retirement_state == 1) {
                reinterpret_cast<NativeAnimationRetirePoolView*>(current_animation_pool)
                    ->queue_retired_animation_44f840(link->node_access(), &pending);
            } else if (link->node_access()->retirement_state == 0) {
                if (link->node_access()->update() != 0) {
                    reinterpret_cast<NativeAnimationRetirePoolView*>(current_animation_pool)
                        ->queue_retired_animation_44f840(link->node_access(), &pending);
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
