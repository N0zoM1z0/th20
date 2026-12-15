#include "FloatConstants.hpp"
#include "ReimuBomb.hpp"
#include "ReimuBombNativeViews.hpp"
#include "NativeBombPulseViews.hpp"
#include "Player.hpp"
#include "DamageRegion.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "SoundInf.hpp"
#include "NativeCardFinishViews.hpp"
#include "NativeScreenEffect.hpp"

namespace th20 {

std::int32_t BombReimuAInf::update() {
    player(0)->set_bomb_invulnerability(40);
    auto* group = &orbs;
    ReimuBombOrb* orb;
    bomb_animation.set_position_forward(player(0)->position_ref());

    if (age.at_least(120)) {
        std::int32_t live_count = 0;
        for (auto& orb : group->entries) {
            if (orb.animation.is_valid()) {
                ++live_count;
                break;
            }
        }
        if (live_count == 0) {
            cancel_animation_handle(bomb_animation);
            return -1;
        }
    }
    if (age.equals(240)) {
        group->retire_all();
        cancel_animation_handle(bomb_animation);
    } else {
        if (age.changed()) {
            if (age.equals(0)) {
                orb = group->entries;
                Angle angle(0.0f);
                for (std::int32_t index = 0; index < 8; ++index, ++orb) {
                    orb->initialize(index, player(0)->position_ref(),15);
                    orb->motion.select_orbit();
                    orb->motion.set_orbit_radius(0.0f);
                    orb->motion.set_angle(static_cast<float>(angle));
                    orb->motion.set_radial_speed(constants::pi / constants::sixty_four);
                    orb->angular_step = constants::pi / constants::thirty;
                    angle += constants::pi * constants::two / constants::eight;
                }
            } else if (age.equals(40)) {
                Angle angle(0.0f);
                orb = &group->entries[8];
                process_sound.request_effect_at(0x2c,player(0)->position_ref().x);
                for (std::int32_t index = 0; index < 8; ++index, ++orb) {
                    orb->initialize(index,player(0)->position_ref(),7);
                    orb->motion.select_orbit();
                    orb->motion.set_orbit_radius(0.0f);
                    orb->motion.set_angle(static_cast<float>(angle));
                    orb->motion.set_radial_speed(constants::negative_pi / constants::sixty_four);
                    orb->angular_step = constants::negative_pi / constants::thirty;
                    angle += constants::pi * constants::two / constants::eight;
                }
            }
        }
        orb = group->entries;
        for (std::int32_t index = 0; index < 24; ++index, ++orb) {
            if (!orb->active)
                continue;
            orb->update();
            if (orb->damage.resolve()) {
                if (reinterpret_cast<ReimuDamageRegionView*>(orb->damage.resolve())->accumulated_damage() >= 300) {
                    orb->retire();
                    process_sound.request_effect_at(0x1b,orb->motion.position_ref().x);
                    screen_effect_default(1,4,6,6,0);
                    continue;
                }
                reinterpret_cast<ReimuDamageHandleView*>(&orb->damage)->set_position(orb->motion.position_ref());
            }
        }
        group = &orbs;
        orb = group->entries;
        for (std::int32_t index = 0; index < 24; ++index, ++orb) {
            if (!orb->active)
                continue;
            if (age % 8 != index % 8)
                continue;
            bullet_controller(0)->cancel_near_limited(orb->motion.position_ref(),64.0f,0,99999,0);
            laser_controller(0)->cancel_near(orb->motion.position_ref(),64.0f,0,1);
        }
    }
    age++;
    return 0;
}

} // namespace th20
