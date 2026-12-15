#include "NativeParticleAnimationAccess.hpp"
namespace th20 {
std::int32_t NativeParticleAnimationAccess::age_value() const {
    return static_cast<std::int32_t>(age);
}
std::uint32_t& NativeParticleAnimationAccess::color_ref() {
    return base.color;
}
}
