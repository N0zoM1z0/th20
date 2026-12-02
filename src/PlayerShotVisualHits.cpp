#include "PlayerStorage.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom progress_random;
extern const float native_pi;
std::int32_t PlayerShot::hit_visual(const Vector3&, const Vector2*, float, float) {
    auto* effects=context->effect_info();
    auto* file=effects->animation_file(0);
    float spread;
    auto& angle=motion.angle_ref();
    spread=progress_random.signed_range(native_pi/180.0f*20.0f);
    AnimationHandle handle=file->spawn("effect",148,motion.position_ref(),static_cast<float>(angle+spread),-1,nullptr);
    return finish_hit();
}
std::int32_t PlayerShot::hit_growing_visual(const Vector3&, const Vector2*, float, float) {
    auto* effects=context->effect_info();
    auto* file=effects->animation_file(0);
    float spread;
    auto& angle=motion.angle_ref();
    spread=progress_random.signed_range(native_pi/180.0f*20.0f);
    AnimationHandle handle=file->spawn("effect",148,motion.position_ref(),static_cast<float>(angle+spread),-1,nullptr);
    auto* animation=handle.resolve();
    animation->interpolate_scale_range(20,0,{1.0f,1.0f},{3.0f,3.0f});
    animation->set_red(static_cast<std::uint8_t>(progress_random.bounded(128))+127);
    animation->set_green(static_cast<std::uint8_t>(progress_random.bounded(128))+64);
    animation->set_blue(static_cast<std::uint8_t>(progress_random.bounded(64))+64);
    return finish_hit();
}
}
