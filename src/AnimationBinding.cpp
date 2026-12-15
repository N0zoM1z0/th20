#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include <cstring>
#include <type_traits>
// The template clone copies the native object representation, including
// all Timer fields. It must not invoke a current-frame assignment operator.
// Require the real standard-layout base with trivial copy construction
// and destruction; assignment is a separate native Timer protocol.
static_assert(std::is_standard_layout_v<th20::AnimationBase>);
static_assert(std::is_trivially_copy_constructible_v<th20::AnimationBase>);
static_assert(std::is_trivially_destructible_v<th20::AnimationBase>);
namespace th20 {
SprtInf* SprtInf::find_child(std::int32_t identifier, std::int32_t ordinal) {
    IntrusiveLink<SprtInf>* link = &child_links[1];
    while (link) {
        SprtInf* animation = link->node_value();
        if (animation && animation != this) {
            if (static_cast<std::int16_t>(animation->base.script_id) == identifier || identifier == -1) {
                if (ordinal == 0) return animation;
                --ordinal;
            }
            if (animation->child_links[1].next_value()) {
                SprtInf* found = animation->find_child(identifier, ordinal);
                if (found) return found;
            }
            if (static_cast<std::int16_t>(base.script_id) == -2 && !link->next_value())
                return link->node_value();
        }
        link = link->next_value();
    }
    return nullptr;
}
}

namespace th20 {
void SprtInf::copy_base(const SprtInf* source) {
    std::memcpy(&base, &source->base, sizeof(base));
}
void SprtInf::clear_retirement_state() { retirement_state = 0; }
void SprtInf::set_update_callback(AnimationEntryCallback value) { update_callback = value; }
void SprtInf::set_sprite_remap_callback(AnimationScriptCallback value) { sprite_remap_callback = value; }
void SprtInf::clear_pending_fields() {
    set_update_callback(0);
    set_sprite_remap_callback(0);
}
void SprtGroupInf::apply_template(SprtInf* animation, std::int32_t script) {
    animation->clear_retirement_state();
    animation->clear_pending_fields();
    animation->copy_base(&templates[script]);
    animation->age = 0;
    animation->script_time = 0;
}
}
