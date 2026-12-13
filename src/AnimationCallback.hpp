#pragma once
#include <cstdint>
namespace th20 {
class Animation;
// Native SprtFuncBaseInf: vptr followed by its Animation receiver.
class AnimationCallback {
public:
    Animation* animation;
    explicit AnimationCallback(Animation* receiver);
    virtual ~AnimationCallback();
    virtual std::int32_t update();
    virtual std::int32_t draw();
    virtual std::int32_t slot_0c();
    virtual std::int32_t interrupt(std::int32_t event);
    // Sixth slot; every reviewed vtable keeps the folded one-argument default.
    virtual std::int32_t slot_14(std::int32_t value);
};
#if defined(_M_IX86)
static_assert(sizeof(AnimationCallback) == 8);
#endif
std::int32_t bullet_animation_script(Animation* animation, std::int32_t script);
}
