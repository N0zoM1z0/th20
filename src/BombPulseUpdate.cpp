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
extern const float native_stage_offset_1200;

std::int32_t NativeBombPulse::update() {
    Animation* animation = pulse_handle.resolve();
    auto* owner = reinterpret_cast<NativeBombPlayerView*>(player(0));
    owner->set_invulnerability_479060(40);
    std::int32_t duration = 300;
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
            polar(center, static_cast<float>(spawn_heading), 208.0f);
            center += spawn_position;
            DamageHandle damage;
            damage = hit_controller(0)->create_rectangle(center, 512.0f,
                32.0f, static_cast<float>(spawn_heading), 0, 50);
            damage.enable_damage_flag4();

            polar(center, static_cast<float>(spawn_heading), 240.0f);
            center += spawn_position;
            damage = hit_controller(0)->create_rectangle(center, 512.0f,
                128.0f, static_cast<float>(spawn_heading), 0, 15);
            damage.enable_damage_flag4();

            polar(center, static_cast<float>(spawn_heading), 304.0f);
            center += spawn_position;
            damage = hit_controller(0)->create_rectangle(center, 512.0f,
                256.0f, static_cast<float>(spawn_heading), 0, 15);
            damage.enable_damage_flag4();
        }
    }

    Vector3 center, dimensions;
    std::int32_t ordinal = 0;
    std::int32_t child_script = 0x39;
    Animation* child;
    while ((child = pulse_handle.find_child(child_script, ordinal)) != nullptr) {
        dimensions.x = animation->scale_x_value() * 48.0f;
        dimensions.y = animation->scale_y_value() * 160.0f;
        child->raw_world_position(center);
        bullet_controller(0)->cancel_in_rectangle(
            center, dimensions, static_cast<float>(spawn_heading), 0, 0);
        laser_controller(0)->cancel_in_rectangle(
            center, dimensions, static_cast<float>(spawn_heading), 0, 1);
        ++ordinal;
    }
    age++;
    return 0;
}

} // namespace th20
