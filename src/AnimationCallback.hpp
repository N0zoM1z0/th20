#pragma once
#include <cstdint>
namespace th20 {
class SprtInf;
// SprtFuncBaseInf: vtable pointer followed by the owning SprtInf.
class SprtFuncBaseInf {
public:
    SprtInf* animation;
    explicit SprtFuncBaseInf(SprtInf* receiver);
    virtual ~SprtFuncBaseInf();
    virtual std::int32_t update();
    virtual std::int32_t draw();
    virtual std::int32_t on_release();
    virtual std::int32_t interrupt(std::int32_t event);
    // Sixth slot; every known vtable uses the shared one-argument default.
    virtual std::int32_t unused_callback(std::int32_t value);
};
#if defined(_M_IX86)
static_assert(sizeof(SprtFuncBaseInf) == 8);
#endif
std::int32_t bullet_animation_script(SprtInf* animation, std::int32_t script);
}
