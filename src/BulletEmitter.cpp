// Bullet emitter (0x004818E0): spawn one bullet of a shot pattern.
// The game used an older MSVC STL whose std::move (0x0040B280) and
// shared_ptr move assignment (0x0047C530) are out-of-line calls; they are
// defined in ShotSharedPtrMoveLegacy.cpp and declared here.
#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "ShotMetadata.hpp"
#include <memory>
#include <utility>
namespace std {
template <>
__declspec(noinline)
shared_ptr<EtamaArgInf>&& move<shared_ptr<EtamaArgInf>&>(shared_ptr<EtamaArgInf>&) noexcept;
template <>
shared_ptr<EtamaArgInf>&
shared_ptr<EtamaArgInf>::operator=(shared_ptr<EtamaArgInf>&&) noexcept;
}
#include "Bullet.hpp"
#include "BulletStyle.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "AnimationCallback.hpp"
#include "SprtCtrlInf.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "Player.hpp"
#include "CollisionGeometry.hpp"
#include <cstdint>
#include <memory>
#include <utility>
#include <cmath>

namespace th20 {
// Cancel script per bullet color (0x005AEFF8). Not part of the palette that
// follows it at 0x005AF018.
std::int32_t bullet_cancel_scripts_by_color[8] = {6,10,14,18,22,26,30,36};

extern GameRandom script_random;

std::int32_t BulletInf::emit(const ShotParameters& shot,
                                    std::shared_ptr<ShotMetadata> descriptor,
                                    int column, int row, float player_direction) {
    IntrusiveLink<Bullet>* free_link = free.front();
    if (free_link == nullptr) return 1;
    Bullet* bullet = free_link->node_value();
    bullet->link.detach();
    active.prepend(&bullet->link);
    ShotMetadata* metadata_source = descriptor.get();
    bullet->metadata = std::move(descriptor);
    bullet->select_context(view_index);
    float heading = 0.0f;

    // Both time scales are reset before the row-speed decision; the
    // if-initializer keeps them together. The base speed is a separate local
    // copied into speed, as in the original.
    float base_speed;
    // With several rows, each row is slower by a fixed step.
    if (bullet->time_scale = constants::one, bullet->secondary_time_scale = constants::one; shot.rows > 1)
        base_speed = shot.speed - ((shot.speed-shot.speed_step)*static_cast<float>(row)) /
                (static_cast<float>(shot.rows)-constants::one);
    else
        base_speed = shot.speed;
    float speed = base_speed;
    bullet->initial_speed = speed;
    // Spread pattern.
    switch (static_cast<std::uint16_t>(metadata_source->spread_pattern)) {
      case bullet_spread_pattern::fan_aimed: case bullet_spread_pattern::fan: {
        float angular;
        // Odd counts center a bullet on the aim; even counts straddle it.
        // The odd branch comes first, as in the original.
        if (shot.count & 1)
            angular = static_cast<float>((column+1)/2) * shot.angle_step;
        else
            angular = static_cast<float>(column/2) * shot.angle_step + shot.angle_step*constants::half;
        heading+=angular;
        if (column & 1) heading*=constants::negative_one;
        // The mode is re-read from the metadata as an unsigned 16-bit word.
        if (static_cast<std::uint16_t>(metadata_source->spread_pattern)==0) heading+=player_direction;
        heading+=shot.angle;
        break;
      }
      case bullet_spread_pattern::ring_aimed: heading+=player_direction; [[fallthrough]];
      case bullet_spread_pattern::ring:
        // Ring: add the column fraction first, then the row and shot angle.
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      case bullet_spread_pattern::offset_ring_aimed: heading+=player_direction; [[fallthrough]];
      case bullet_spread_pattern::offset_ring:
        // Offset ring: half a step, the column fraction, then the row and
        // shot angle, in this floating-point order.
        heading += constants::pi/static_cast<float>(shot.count);
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      case bullet_spread_pattern::random_angle: {
        // The random sample is stored before shot.angle is added.
        float sample_angle6;
        sample_angle6 = script_random.signed_range(shot.angle_step);
        heading = sample_angle6 + shot.angle;
        break;
      }
      case bullet_spread_pattern::ring_random_speed: {
        // The random sample is stored before shot.speed is added.
        float sample_speed7;
        sample_speed7 = script_random.range(shot.speed_step);
        speed = sample_speed7 + shot.speed;
        // The column fraction is added first.
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      }
      case bullet_spread_pattern::random_angle_and_speed: {
        // Each random sample is stored before its shot field is added.
        float sample_angle8;
        sample_angle8 = script_random.signed_range(shot.angle_step);
        heading = sample_angle8 + shot.angle;
        float sample_speed8;
        sample_speed8 = script_random.range(shot.speed_step);
        speed = sample_speed8 + shot.speed;
        break;
      }
      case bullet_spread_pattern::fan_ring_aimed: case bullet_spread_pattern::fan_ring:
        heading = (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        // Odd row counts first, as in cases 0/1. The row mask is 0xfffe,
        // not ~1: it also clears the upper 16 bits.
        if (shot.rows&1) {
           heading = static_cast<float>((row+1)/2)*shot.angle_step+heading;
           if (shot.rows>1)
             speed=(static_cast<float>((row+1)&0xfffe)*(shot.speed_step-shot.speed)) /
                   static_cast<float>(shot.rows-1)+shot.speed;
        } else {
           heading = static_cast<float>(row/2)*shot.angle_step+shot.angle_step*constants::half+heading;
           if (shot.rows>1)
             speed=(static_cast<float>(row&0xfffe)*(shot.speed_step-shot.speed)) /
                   static_cast<float>(shot.rows-1)+shot.speed;
        }
        if (row&1)heading*=constants::negative_one;
        // The mode is re-read from the metadata.
        if (static_cast<std::uint16_t>(metadata_source->spread_pattern)==9)heading+=player_direction;
        heading+=shot.angle;
        break;
      case bullet_spread_pattern::ellipse: {
        float circle_angle = (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading=circle_angle;
        // Both trig calls take the stored heading, not circle_angle.
        float cos_sample;
        cos_sample=scalar_math::cosine(heading);
        const float a=cos_sample*shot.speed;
        float sin_sample;
        sin_sample=scalar_math::sine(heading);
        const float b=sin_sample*shot.speed_step;
        // The game's own norm and arctangent, not CRT hypot/atan2.
        speed=geometry::norm_xy(a,b);
        heading=scalar_math::arctangent(b,a)+shot.angle;
        break;
      }
      case bullet_spread_pattern::pinched_offset_ring: {
        float circle_angle=(static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count)+constants::pi/static_cast<float>(shot.count);
        // Adds to the previous heading rather than overwriting it.
        heading+=circle_angle+shot.angle;
        // Speed is scaled by 1 - |sin(angle)| * speed_step.
        speed=(constants::one-scalar_math::absolute(scalar_math::sine(circle_angle))*shot.speed_step)*speed;
        break;
      }
    }
    bullet->speed=speed;
    bullet->angle=add_angles(heading,0.0f);
    bullet->position=shot.position;
    if (metadata_source->radial_spawn_offset!=0.0f) {
        FVector delta;
        polar(delta,static_cast<float>(bullet->angle),metadata_source->radial_spawn_offset);
        bullet->position.x += delta.x;
        bullet->position.y += delta.y;
    }
    bullet->position.z=constants::one_tenth;
    bullet->state=bullet_state::active;
    bullet->flags.bits|=bullet_flag::in_use;
    bullet->state_timer=0;
    bullet->lifetime_timer=0;
    bullet->collision_cooldown=0;
    bullet->scale=constants::one;
    bullet->scale_interpolation.stop();
    polar(bullet->velocity,heading,speed);
    bullet->bullet_color_index=static_cast<std::int16_t>(shot.color);
    bullet->bullet_type=static_cast<std::int16_t>(shot.type);
    bullet->unread_word_after_state=0;
    bullet->flags.bits&=~bullet_flag::deactivate_on_update;
    bullet->flags.bits&=~bullet_flag::cleared_on_spawn;
    bullet->flags.bits|=bullet_flag::collision_enabled;
    bullet->graze_interval=60;
    bullet->graze_timer=0;
    bullet->graze_contact_timer=0;
    bullet->graze_absence_timer=0;
    bullet->graze_charges=3;

    bullet->animation=current_animation_pool->allocate_animation();
    // Reset the new animation before binding it to the bullet.
    bullet->animation->reset();
    bullet->animation->user_data=bullet;
    bullet->animation->set_sprite_remap_callback(bullet_animation_script);
    // Load the script directly (not via bind_animation); the script is
    // resolved through type_to_script (0x004856C0).
    file->load_script(bullet->animation,type_to_script(shot.type));
    bullet->flags.bits|=bullet_flag::circular_collision;
    bullet->animation->base.flags.placement_bits.viewport_placement_mode=anm_viewport_placement::centered_playfield;

    // The style entry (0x158 bytes) is indexed afresh at each use.
    if (bullet_styles[shot.type].child_script!=0) {
        // The child animation comes from the Context's bullet controller
        // file (+0x286D8C), looked up again rather than using this->file.
        bullet->animation_handle=context->bullet_controller()->file->spawn(nullptr,bullet_styles[shot.type].child_script,bullet->position,0.0f,-1,nullptr);
    }
    bullet->style=&bullet_styles[shot.type];
    bullet->color=0xffd08080u;
    switch(bullet_styles[shot.type].cancel_type) {
      case BulletCancelBehavior::color_index_pair: bullet->cancel_script=static_cast<int>(shot.color)*2+6;break;
      case BulletCancelBehavior::per_color_script:
        // Map the color through bullet_cancel_scripts_by_color.
        bullet->cancel_script=bullet_cancel_scripts_by_color[shot.color];
        break;
      case BulletCancelBehavior::no_cancel_script: bullet->cancel_script=-1;bullet->flags.bits|=bullet_flag::circular_collision;break;
      case BulletCancelBehavior::fixed_blue_cancel: bullet->cancel_script=18;break;
      case BulletCancelBehavior::fixed_red_cancel: bullet->cancel_script=8;break;
      case BulletCancelBehavior::color_entry_script:
        // Indexed by the stored 16-bit bullet type (+0x4C, sign-extended),
        // not shot.type.
        bullet->cancel_script=bullet_styles[static_cast<std::int16_t>(bullet->bullet_type)].colors[shot.color].words[BulletColorStyle::cancel_script_index];
        bullet->color=bullet_styles[static_cast<std::int16_t>(bullet->bullet_type)].colors[shot.color].words[BulletColorStyle::graze_color_index];
        bullet->flags.bits|=bullet_flag::circular_collision;break;
      case BulletCancelBehavior::fixed_red_large_cancel: bullet->cancel_script=263;bullet->flags.bits|=bullet_flag::circular_collision;break;
      case BulletCancelBehavior::fixed_magenta_large_cancel: bullet->cancel_script=266;bullet->flags.bits|=bullet_flag::circular_collision;break;
      case BulletCancelBehavior::fixed_blue_large_cancel: bullet->cancel_script=269;bullet->flags.bits|=bullet_flag::circular_collision;break;
      case BulletCancelBehavior::fixed_yellow_large_cancel: bullet->cancel_script=278;bullet->flags.bits|=bullet_flag::circular_collision;break;
    }
    bullet->flags.bits &= ~bullet_flag::effect_mode;
    bullet->draw_group=bullet_styles[shot.type].draw_group;
    // Uses alternate_sound (metadata+0x40), not +0x44.
    bullet->sound_effect_index=metadata_source->alternate_sound;
    bullet->command_index=5;
    // The radius is stored once, then copied to Y before X.
    float radius = bullet_radius(static_cast<int>(shot.type));
    bullet->size.y=radius;
    bullet->size.x=radius;
    bullet->command_flags.bits=0;
    // Clear the loop counter (+0x3C) and start at the metadata's 32-bit
    // initial command index.
    bullet->command_loop_remaining=0;
    bullet->extended_command_index=metadata_source->initial_command_index;
    // An out-of-range index and a first command other than opcode 1 share
    // one interrupt(2) call.
    if (bullet->extended_command_index<metadata_source->commands.size() &&
        metadata_source->commands[bullet->extended_command_index].opcode==bullet_command::enter_spawn_animation) {
            // The command is indexed again for each use. The opcode-1
            // operand (+0x10) is a signed 16-bit ECL event id.
            if (static_cast<std::int16_t>(metadata_source->commands[bullet->extended_command_index].int_a)!=1)
                bullet->animation->interrupt(
                    static_cast<std::int16_t>(metadata_source->commands[bullet->extended_command_index].int_a)+7);
            bullet->state=bullet_state::spawning;
            // Step the spawn position back by four frames of velocity
            // (4.0f is the constant at 0x0056C8E0).
            bullet->position-=bullet->velocity*4.0f;
            ++bullet->extended_command_index;
    } else bullet->animation->interrupt(2);
    bullet->run_extended_commands();
    bullet->animation->update();
    if (safe_distance_squared>0.0f) {
        // Remove bullets spawned too close to the player. position_ref()
        // is passed straight through without a local reference.
        if (geometry::squared_distance_xy(
                bullet->position,context->player()->position_ref())<safe_distance_squared) {
            bullet->deactivate();
            return -1;
        }
    }
    return 0;
}
} // namespace th20
