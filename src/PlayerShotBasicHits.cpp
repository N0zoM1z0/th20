#include "PlayerStorage.hpp"
#include "SoundInf.hpp"
namespace th20 {
extern SoundInf process_sound;
std::int32_t PlayerShot::hit_standard(const Vector3&, const Vector2*, float, float) {
    return finish_hit();
}
std::int32_t PlayerShot::hit_sound(const Vector3& position, const Vector2*, float, float) {
    process_sound.request_effect_at(40, position.x);
    return finish_hit();
}
}