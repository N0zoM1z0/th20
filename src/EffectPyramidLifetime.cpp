#include "EffectPyramid.hpp"

#include "DiagnosticObjectFactories.hpp"

using namespace th20;

EffectPyramidInf::EffectPyramidInf(Animation* owner)
    : AnimationCallback(owner), field_140(0.0f), radius(0.0f),
      highlighted(0), draw_center(0), flashes{} {}

std::int32_t EffectPyramidInf::slot_0c() {
    for (auto& marker : markers) {
        marker.retire();
    }
    center_marker.retire();
    driver.retire();
    return 0;
}

namespace th20 {
extern template EffectPyramidInf* DiagnosticAllocator::allocate_object<EffectPyramidInf, Animation*>(const char*, Animation*);

std::int32_t __cdecl spawn_pyramid_effect(
    Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectPyramidInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effpyramid.cpp:379 EffectPyramidInf",
        animation);
    return effect->initialize(*parameters, token);
}
}
