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
extern const float native_pi, native_negative_pi, native_two;
extern const float native_mesh_frame_x_56fa28;
extern const float native_viewport_near_56f280, native_eight_56d7bc;

std::int32_t BombReimuAInf::update() {
    reinterpret_cast<NativeBombPlayerView*>(player(0))->set_invulnerability_479060(40);
    auto* group = &orbs;
    ReimuBombOrb* orb;
    handle_74.set_position_forward(player(0)->position_ref());

    if (age.at_least(120)) {
        std::int32_t live_count = 0;
        for (auto& orb : group->entries) {
            if (orb.animation.is_valid()) {
                ++live_count;
                break;
            }
        }
        if (live_count == 0) {
            cancel_animation_handle(handle_74);
            return -1;
        }
    }
    if (age.equals(240)) {
        group->retire_all();
        cancel_animation_handle(handle_74);
    } else {
        if (age.changed()) {
            if (age.equals(0)) {
                orb = group->entries;
                Angle angle(0.0f);
                for (std::int32_t index = 0; index < 8; ++index, ++orb) {
                    orb->initialize(index, player(0)->position_ref(),15);
                    orb->motion.select_orbit();
                    orb->motion.set_parameter_20(0.0f);
                    orb->motion.set_angle(static_cast<float>(angle));
                    orb->motion.set_parameter_24(native_pi / native_mesh_frame_x_56fa28);
                    orb->angular_step = native_pi / native_viewport_near_56f280;
                    angle += native_pi * native_two / native_eight_56d7bc;
                }
            } else if (age.equals(40)) {
                Angle angle(0.0f);
                orb = &group->entries[8];
                process_sound.request_effect_at(0x2c,player(0)->position_ref().x);
                for (std::int32_t index = 0; index < 8; ++index, ++orb) {
                    orb->initialize(index,player(0)->position_ref(),7);
                    orb->motion.select_orbit();
                    orb->motion.set_parameter_20(0.0f);
                    orb->motion.set_angle(static_cast<float>(angle));
                    orb->motion.set_parameter_24(native_negative_pi / native_mesh_frame_x_56fa28);
                    orb->angular_step = native_negative_pi / native_viewport_near_56f280;
                    angle += native_pi * native_two / native_eight_56d7bc;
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
                    screen_effect_default_425090(1,4,6,6,0);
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
