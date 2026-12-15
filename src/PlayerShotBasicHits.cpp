#include "SystemProtocol.hpp"
#include "PlayerStorage.hpp"
#include "SoundInf.hpp"
namespace th20 {
extern SoundInf process_sound;
std::int32_t ShotInf::hit_standard(const FVector&, const Vector2*, float, float) {
    return finish_hit();
}
std::int32_t ShotInf::hit_sound(const FVector& position, const Vector2*, float, float) {
    process_sound.request_effect_at(sound_effect::player_shot_hit, position.x);
    return finish_hit();
}
}