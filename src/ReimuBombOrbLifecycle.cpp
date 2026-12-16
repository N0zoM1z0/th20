#include "SystemProtocol.hpp"
#include "ReimuBomb.hpp"
#include "Player.hpp"
#include "AnimationFile.hpp"
#include "HitCtrlInf.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "SoundInf.hpp"
#include "CardFinish.hpp"

namespace th20 {

void ReimuBombOrb::initialize(std::int32_t index, const FVector& position, std::int32_t strength) {
    {
        motion.set_motion_vector(position);
    }
    animation = player(0)->animation_file_ref()->spawn(
        "pl00",0x2e,motion.position_ref(),0.0f,-1,nullptr);
    active = 1;
    age = 0;
    ordinal = index;
    damage = hit_controller(0)->create_circle(motion.position_ref(),56.0f,0.0f,9999,strength);
    HitInf* region = damage.resolve();
    region->set_hit_interval(3);
    region->enable_bomb_damage();
}

void ReimuBombOrb::retire() {
    if (!retired) {
        if (active) {
            process_sound.request_effect_at(sound_effect::shot_burst,motion.position_ref().x);
            bullet_controller(0)->cancel_near_limited(motion.position_ref(),128.0f,0,99999,0);
            laser_controller(0)->cancel_near(motion.position_ref(),128.0f,1,1);
            hit_controller(0)->create_circle(motion.position_ref(),64.0f,8.0f,11,100).enable_bomb_damage();
        }
        cancel_animation_handle(animation);
        active = 0;
        if (damage.get())
            damage.retire();
        damage = 0u;
    } else {
        animation.retire();
    }
}

} // namespace th20
