#pragma once
#include <cstdint>
namespace th20 {
class SprtInf;
// Native SprtFuncBaseInf: vptr followed by its SprtInf receiver.
class SprtFuncBaseInf {
public:
    SprtInf* animation;
    explicit SprtFuncBaseInf(SprtInf* receiver);
    virtual ~SprtFuncBaseInf();
    virtual std::int32_t update();
    virtual std::int32_t draw();
    virtual std::int32_t on_release();
    virtual std::int32_t interrupt(std::int32_t event);
    // Sixth slot; every reviewed vtable keeps the folded one-argument default.
    virtual std::int32_t unused_callback(std::int32_t value);
};
#if defined(_M_IX86)
static_assert(sizeof(SprtFuncBaseInf) == 8);
#endif
std::int32_t bullet_animation_script(SprtInf* animation, std::int32_t script);
}
