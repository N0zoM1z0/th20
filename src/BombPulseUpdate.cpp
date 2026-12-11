#include "NativeBombPulseViews.hpp"
#include "Animation.hpp"
#include "Player.hpp"
#include "HitCtrlInf.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "MotionMath.hpp"
#include "NativeCardFinishViews.hpp"

namespace th20 {
extern const float native_one, native_half, native_pi, native_zero_56e0e8;
extern const float native_stage_offset_1200, native_stage_period_512;
extern const float native_screen_height_128_56cd98;
extern const float native_bomb_pulse_length_208 = 208.0f;
extern const float native_bomb_pulse_length_240 = 240.0f;
extern const float native_bomb_pulse_length_304 = 304.0f;
extern const float native_bomb_pulse_scale_48 = 48.0f;
extern const float native_bomb_pulse_scale_160 = 160.0f;
extern const float native_bomb_pulse_width_32 = 32.0f;
extern const float native_bomb_pulse_width_256 = 256.0f;

std::int32_t NativeBombPulse::update() {
    Animation* animation = pulse_handle.resolve();
    auto* owner = reinterpret_cast<NativeBombPlayerView*>(player(0));
    owner->set_invulnerability_479060(40);
    const std::int32_t duration = 300;
    if (!animation) {
        cancel_animation_handle(handle_74);
        return -1;
    } else if (age.at_most(duration)) {
        if (age.equals(duration)) {
            cancel_animation_handle(pulse_handle);
            cancel_animation_handle(handle_74);
            Player* target = player(0);
            target->set_field_20ec(native_one);
            player(0)->clear_entity_flag2();
        }
        animation->set_rotation(static_cast<float>(spawn_heading));
        if (0.0f > player(0)->vector_20c4_ref().x)
            spawn_heading -= native_pi / native_stage_offset_1200;
        else if (player(0)->vector_20c4_ref().x > native_zero_56e0e8)
            spawn_heading += native_pi / native_stage_offset_1200;
        Player* target = player(0);
        target->set_field_20ec(native_half);
        spawn_position = player(0)->position_ref();
        if (age.every(3)) {
            Vector3 center;
            center.z = 0.0f;
            polar(center, static_cast<float>(spawn_heading), native_bomb_pulse_length_208);
            center += spawn_position;
            DamageHandle damage;
            HitCtrlInf* hits = hit_controller(0);
            damage = hits->create_rectangle(center, native_stage_period_512,
                native_bomb_pulse_width_32, static_cast<float>(spawn_heading), 0, 50);
            damage.enable_damage_flag4();

            polar(center, static_cast<float>(spawn_heading), native_bomb_pulse_length_240);
            center += spawn_position;
            hits = hit_controller(0);
            damage = hits->create_rectangle(center, native_stage_period_512,
                native_screen_height_128_56cd98, static_cast<float>(spawn_heading), 0, 15);
            damage.enable_damage_flag4();

            polar(center, static_cast<float>(spawn_heading), native_bomb_pulse_length_304);
            center += spawn_position;
            hits = hit_controller(0);
            damage = hits->create_rectangle(center, native_stage_period_512,
                native_bomb_pulse_width_256, static_cast<float>(spawn_heading), 0, 15);
            damage.enable_damage_flag4();
        }
    }

    Vector3 center, dimensions;
    for (std::int32_t ordinal = 0;; ++ordinal) {
        Animation* child = pulse_handle.find_child(0x39, ordinal);
        if (!child)
            break;
        dimensions.x = animation->scale_x_value() * native_bomb_pulse_scale_48;
        dimensions.y = animation->scale_y_value() * native_bomb_pulse_scale_160;
        // Native Marisa uses separate raw-position and parent-transform
        // members. The established spawn helper expresses the same
        // unscaled recursive composition; that call boundary is still open.
        child->world_position_for_spawn(center);
        bullet_controller(0)->cancel_in_rectangle(
            center, dimensions, static_cast<float>(spawn_heading), 0, 0);
        laser_controller(0)->cancel_in_rectangle(
            center, dimensions, static_cast<float>(spawn_heading), 0, 1);
    }
    age++;
    return 0;
}

} // namespace th20
