#include "PlayerStorage.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "GameRandom.hpp"
namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_pi;
void shot_hit_notification(std::int32_t);
std::int32_t PlayerShot::hit_effect(const Vector3&,const Vector2*,float,float) {
    auto* effects=context->effect_info();
    auto* file=effects->animation_file(0);
    float spread;
    auto& angle=motion.angle_ref();
    spread=process_bullet_random.signed_range(native_pi/180.0f*20.0f);
    AnimationHandle handle=file->spawn("effect",148,motion.position_ref(),
        static_cast<float>(angle+spread+3.14159265358979323846f),-1,nullptr);
    auto* animation=handle.resolve();
    animation->set_red(static_cast<std::uint8_t>(process_bullet_random.bounded(128))+127);
    animation->set_green(static_cast<std::uint8_t>(process_bullet_random.bounded(64))+64);
    animation->set_blue(static_cast<std::uint8_t>(process_bullet_random.bounded(64))+64);
    animation->set_alpha(static_cast<std::uint8_t>(process_bullet_random.bounded(64))+96);
    shot_hit_notification(50);
    return finish_hit();
}
}
