#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Session.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
// The real animation-owner pointer and method ABI share one narrow declaration.
void Bullet::select_context(std::int32_t index) {
    view_index = index;
    context = &session.context(view_index);
}

IntrusiveList<Bullet>& BulletInf::free_list() { return free; }

void Bullet::deactivate() {
    if (state == bullet_state::inactive) return;
    link.detach();
    context->bullet_controller()->free_list().prepend(&link);
    state = bullet_state::inactive;
    state_timer = 0;
    lifetime_timer = 0;
    graze_timer = 0;
    graze_contact_timer = 0;
    graze_absence_timer = 0;
    unread_word_after_state = 0;
    script_parameter = 0;
    flags.bits &= ~bullet_flag::in_use;
    flags.bits &= ~bullet_flag::collision_only;
    flags.bits &= ~bullet_flag::frozen;
    flags.bits &= ~bullet_flag::scaled_collision;
    animation_handle.retire();
    current_animation_pool->release_animation(animation);
    metadata.reset();
}
} // namespace th20
