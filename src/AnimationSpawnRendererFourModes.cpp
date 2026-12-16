#include "IntrusiveListAnimation.hpp"
// The four RendererGroup spawn modes: enqueue an animation and register its
// handle. They share the two-list owner used by SprtGroupInf::spawn.
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "IntrusiveLink.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
namespace th20 {
SprtID RendererGroup::spawn_normal(SprtInf* anim) {
    anim->renderer_group=reinterpret_cast<std::uintptr_t>(this);
    auto* const list=&main;
    list->append(&anim->renderer_link);
    return current_animation_pool->assign_handle(anim);
}
SprtID RendererGroup::spawn_main_front(SprtInf* anim) {
    anim->renderer_group=reinterpret_cast<std::uintptr_t>(this);
    auto* const list=&main;
    list->prepend(&anim->renderer_link);
    return current_animation_pool->assign_handle(anim);
}
SprtID RendererGroup::spawn_secondary_back(SprtInf* anim) {
    anim->renderer_group=reinterpret_cast<std::uintptr_t>(this);
    auto* const list=&secondary;
    list->append(&anim->renderer_link);
    return current_animation_pool->assign_handle(anim);
}
SprtID RendererGroup::spawn_secondary_front(SprtInf* anim) {
    anim->renderer_group=reinterpret_cast<std::uintptr_t>(this);
    auto* const list=&secondary;
    list->prepend(&anim->renderer_link);
    return current_animation_pool->assign_handle(anim);
}
}
