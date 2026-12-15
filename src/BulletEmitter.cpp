// Whole original Bullet emitter at 0x004818E0: 3735B/935 x86 game-owned
// method, one real post-body NOP and two 13/11-entry native switch tables.
// Canonical strict exact: 3735/3735B original method and 3832/3832B
// complete original contribution including 60 E8/69 HIGHLOW fields.
// Preserve authentic Bullet/shot/animation owners, not fabricated storage.
// The enclosing 12140B Bullet command dispatcher remains NONEXACT.
// The original source depended on a legacy MSVC STL specialization: its
// move conversion is a REAL noninlined 8B helper at 0x0040B280 and its
// shared_ptr move assignment a real 63B method at 0x0047C530. Both are
// reconstructed independently in ShotSharedPtrMoveLegacy.cpp under its
// distinct /GS- /sdl- profile. Forward declarations here preserve the
// original E8 call sequence without faking a game-owned trampoline.
// This is a pinned-library ABI overlay; final linked COMDAT/ODR selection
// and portable standard-library behavior remain unverified.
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
// Original game .data (0x005AEFF8..0x005AF017): eight real script IDs.
// This is NOT the adjacent palette beginning at 0x005AF018. Native
// emitter case-1 at 0x004823DA reads this 32-bit table with shot.color.
// Values are independently original PE-attested and the entire new COFF
// .data section is a byte-for-byte copy of the original eight words.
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

    // The two native Timer setters initialize every shot before its row-speed
    // decision. The C++17 if-initializer keeps both real side effects together
    // without introducing an EH call-site padding NOP in this /Od body.
    // Native original first keeps its computed base velocity in a separate
    // stack float, then copies it into the mutable pattern speed before
    // initializing Bullet+0x24. Sharing a single source local removes the
    // original /Od stack copy and alters the machine-code lifetimes.
    float base_speed;
    // Original native +0x112..+0x16E tests rows > 1 before entering the
    // stepped-speed branch; under /Od the branch direction is visible.
    if (bullet->time_scale = constants::one, bullet->secondary_time_scale = constants::one; shot.rows > 1)
        base_speed = shot.speed - ((shot.speed-shot.speed_step)*static_cast<float>(row)) /
                (static_cast<float>(shot.rows)-constants::one);
    else
        base_speed = shot.speed;
    float speed = base_speed;
    bullet->initial_speed = speed;
    // The original /Od source stores exactly one switch-word copy rather
    // than both a named `mode` local and a compiler switch temporary.
    switch (static_cast<std::uint16_t>(metadata_source->spread_pattern)) {
      case 0: case 1: {
        float angular;
        // Original +0x1AD checks odd count, executing the odd branch
        // FIRST; even parity jumps to the second branch at +0x1CD.
        // Do not reverse the logically equivalent branch under MSVC /Od.
        if (shot.count & 1)
            angular = static_cast<float>((column+1)/2) * shot.angle_step;
        else
            angular = static_cast<float>(column/2) * shot.angle_step + shot.angle_step*constants::half;
        heading+=angular;
        if (column & 1) heading*=constants::negative_one;
        // Original +0x223 re-reads the actual 16-bit mode from metadata
        // and tests it as an unsigned word, rather than using the earlier
        // widened switch-local copy.
        if (static_cast<std::uint16_t>(metadata_source->spread_pattern)==0) heading+=player_direction;
        heading+=shot.angle;
        break;
      }
      case 2: heading+=player_direction; [[fallthrough]];
      case 3:
        // Original SSE computes pi*two first, then multiplies the column,
        // adds the resulting fraction to heading BEFORE row/angle terms.
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      case 4: heading+=player_direction; [[fallthrough]];
      case 5:
        // Original 0x2B9..0x33A accumulates pi/count, column fraction,
        // then the row/shot angle in this precise floating-point order.
        heading += constants::pi/static_cast<float>(shot.count);
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      case 6: {
        // Original x87 RNG result first lives in its own float slot;
        // only afterward does the game fetch shot.angle and add it.
        float sample_angle6;
        sample_angle6 = script_random.signed_range(shot.angle_step);
        heading = sample_angle6 + shot.angle;
        break;
      }
      case 7: {
        // Native RNG x87 range return is stored before the independent
        // shot.speed operand is fetched; do not fuse call and addition.
        float sample_speed7;
        sample_speed7 = script_random.range(shot.speed_step);
        speed = sample_speed7 + shot.speed;
        // Original adds column/pi fraction to heading first, not last.
        heading += (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading = static_cast<float>(row)*shot.angle_step+shot.angle+heading;
        break;
      }
      case 8: {
        // Both original RNG calls have independent x87->stack float
        // lifetimes, then separate real ShotParameters member loads.
        float sample_angle8;
        sample_angle8 = script_random.signed_range(shot.angle_step);
        heading = sample_angle8 + shot.angle;
        float sample_speed8;
        sample_speed8 = script_random.range(shot.speed_step);
        speed = sample_speed8 + shot.speed;
        break;
      }
      case 9: case 10:
        heading = (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        // Original +0x48A also executes ODD rows first and jumps to
        // the even branch at +0x4FE. Both paths retain their real
        // signed-half arithmetic and independent stepped-speed formula.
        // Original native 0x00481D9F and 0x00481E1F use `and r32,
        // 0x0000FFFE` (6-byte immediate), NOT `& ~1` (3-byte sign-
        // extended 0xFFFFFFFE). This intentionally zeros high 16 bits
        // of the signed row-derived value before the speed adjustment.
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
        // Original +0x596 reloads the 16-bit metadata mode separately.
        if (static_cast<std::uint16_t>(metadata_source->spread_pattern)==9)heading+=player_direction;
        heading+=shot.angle;
        break;
      case 11: {
        float circle_angle = (static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count);
        heading=circle_angle;
        // Original 0x00481EE0 and 0x00481F08 pass the stored heading,
        // not the temporary circle-angle slot, to both x87 trig calls.
        // This also preserves the original local lifetimes and call ABI.
        float cos_sample;
        cos_sample=scalar_math::cosine(heading);
        const float a=cos_sample*shot.speed;
        float sin_sample;
        sin_sample=scalar_math::sine(heading);
        const float b=sin_sample*shot.speed_step;
        // Original 0x00481F45 and 0x00481F66 directly call the custom
        // game XY-norm and arctangent functions, NOT CRT hypot/atan2.
        speed=geometry::norm_xy(a,b);
        heading=scalar_math::arctangent(b,a)+shot.angle;
        break;
      }
      case 12: {
        float circle_angle=(static_cast<float>(column)*(constants::pi*constants::two))/static_cast<float>(shot.count)+constants::pi/static_cast<float>(shot.count);
        // Original +0x1FDD adds the previous heading, not an overwrite.
        heading+=circle_angle+shot.angle;
        // Original 0x00481FF2 sine -> 0x00481FFA absolute; omitting abs
        // changes the actual wave/amplitude for negative sine values.
        // The nested return is immediately reloaded before fetching the
        // independent shot.speed_step operand (native +0x722..+0x72D).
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
    bullet->state=1;
    bullet->flags.bits|=1u;
    bullet->state_timer=0;
    bullet->lifetime_timer=0;
    bullet->collision_cooldown=0;
    bullet->scale=constants::one;
    bullet->scale_interpolation.stop();
    polar(bullet->velocity,heading,speed);
    bullet->bullet_color_index=static_cast<std::int16_t>(shot.color);
    bullet->bullet_type=static_cast<std::int16_t>(shot.type);
    bullet->unread_word_after_state=0;
    bullet->flags.bits&=~8u;
    bullet->flags.bits&=~4u;
    bullet->flags.bits|=2u;
    bullet->graze_interval=60;
    bullet->graze_timer=0;
    bullet->graze_contact_timer=0;
    bullet->graze_absence_timer=0;
    bullet->graze_charges=3;

    bullet->animation=current_animation_pool->allocate_animation();
    // Original native +0x972 immediately E8-calls 0x004299D0 reset
    // on the newly returned pool SprtInf before binding its bullet owner.
    bullet->animation->reset();
    bullet->animation->user_data=bullet;
    bullet->animation->set_sprite_remap_callback(bullet_animation_script);
    // Original emitter E8 at 0x004822C5 goes to the 338B direct
    // script loader, not the distinct 32B bind_animation wrapper.
    // Original 0x00482297 separately calls 0x004856C0 to resolve script
    // by shot type; directly reading bullet_styles[shot.type].script lost this real E8.
    file->load_script(bullet->animation,type_to_script(shot.type));
    bullet->flags.bits|=0x10u;
    bullet->animation->base.flags.placement_bits.viewport_placement_mode=1;

    // Original x86 recalculates the 0x158-byte BulletStyle index for
    // each independent use, rather than caching a style reference.
    if (bullet_styles[shot.type].child_script!=0) {
        // Original 0x00482310 calls Context::bullet_controller() (the
        // shared physical 0x0040C300 getter), then loads that owner's
        // +0x286D8C file for the child; not this controller's file.
        bullet->animation_handle=context->bullet_controller()->file->spawn(nullptr,bullet_styles[shot.type].child_script,bullet->position,0.0f,-1,nullptr);
    }
    bullet->style=&bullet_styles[shot.type];
    bullet->color=0xffd08080u;
    switch(bullet_styles[shot.type].cancel_type) {
      case BulletCancelBehavior::color_index_pair: bullet->cancel_script=static_cast<int>(shot.color)*2+6;break;
      case BulletCancelBehavior::per_color_script:
        // Original +0xAFA MOV reads a real writable eight-word map at
        // 0x005AEFF8, not the raw shot.color integer.
        bullet->cancel_script=bullet_cancel_scripts_by_color[shot.color];
        break;
      case BulletCancelBehavior::no_cancel_script: bullet->cancel_script=-1;bullet->flags.bits|=0x10u;break;
      case BulletCancelBehavior::fixed_blue_cancel: bullet->cancel_script=18;break;
      case BulletCancelBehavior::fixed_red_cancel: bullet->cancel_script=8;break;
      case BulletCancelBehavior::color_entry_script:
        // Original +0xB48/+0xB74 sign-extends the *stored Bullet type*
        // at +0x4C, not the 32-bit ShotParameters.type, before each
        // independently indexed 0x158-byte style/palette read.
        bullet->cancel_script=bullet_styles[static_cast<std::int16_t>(bullet->bullet_type)].colors[shot.color].words[BulletColorStyle::cancel_script_index];
        bullet->color=bullet_styles[static_cast<std::int16_t>(bullet->bullet_type)].colors[shot.color].words[BulletColorStyle::graze_color_index];
        bullet->flags.bits|=0x10u;break;
      case BulletCancelBehavior::fixed_red_large_cancel: bullet->cancel_script=263;bullet->flags.bits|=0x10u;break;
      case BulletCancelBehavior::fixed_magenta_large_cancel: bullet->cancel_script=266;bullet->flags.bits|=0x10u;break;
      case BulletCancelBehavior::fixed_blue_large_cancel: bullet->cancel_script=269;bullet->flags.bits|=0x10u;break;
      case BulletCancelBehavior::fixed_yellow_large_cancel: bullet->cancel_script=278;bullet->flags.bits|=0x10u;break;
    }
    bullet->flags.bits &= ~0x1800u;
    bullet->draw_group=bullet_styles[shot.type].draw_group;
    // Native +0xC4D reads metadata+0x40 (alternate_sound), NOT +0x44.
    bullet->sound_effect_index=metadata_source->alternate_sound;
    bullet->command_index=5;
    // Original x87 result is stored once at [EBP-0x54], then separately
    // MOVSS-copied into Bullet+0x80 (Y) followed by +0x7C (X).
    float radius = bullet_radius(static_cast<int>(shot.type));
    bullet->size.y=radius;
    bullet->size.x=radius;
    bullet->command_flags.bits=0;
    // Original writes zero to Bullet+0x3C, then copies the full 32-bit
    // ShotMetadata::initial_command_index to Bullet::extended_command_index.
    // Prior source incorrectly read a signed byte from metadata+0x48 and
    // skipped the clear.
    bullet->command_loop_remaining=0;
    bullet->extended_command_index=metadata_source->initial_command_index;
    // Original out-of-range (0x004825A5) and non-opcode-1 (0x004825CD)
    // branches share ONE native interrupt(2) site at 0x004826AC,
    // not the two independent calls emitted by the previous nested if.
    if (bullet->extended_command_index<metadata_source->commands.size() &&
        metadata_source->commands[bullet->extended_command_index].opcode==1) {
            // Original native 0x004825EC and 0x0048261F make TWO
            // additional, separate pmr::vector::operator[] calls after
            // testing opcode at 0x004825C4. The opcode-1 operand at +0x10
            // is a genuine signed 16-bit ECL event ID (MOVSX WORD), not
            // the 32-bit view used for other BulletCommand opcodes.
            if (static_cast<std::int16_t>(metadata_source->commands[bullet->extended_command_index].int_a)!=1)
                bullet->animation->interrupt(
                    static_cast<std::int16_t>(metadata_source->commands[bullet->extended_command_index].int_a)+7);
            bullet->state=2;
            // Original 0x00482681 uses FVector::operator-=, not +=.
            // Its native scalar at +0xD7F is the actual file-backed 4.0f
            // at 0x0056C8E0; the older assumed 2.0f was a gameplay bug.
            bullet->position-=bullet->velocity*4.0f;
            ++bullet->extended_command_index;
    } else bullet->animation->interrupt(2);
    bullet->run_extended_commands();
    bullet->animation->update();
    if (safe_distance_squared>0.0f) {
        // Original 0x004826E5..0x004826F4 passes Player::position_ref's
        // returned reference directly as an EAX argument to the native
        // squared-distance helper. Saving a local const-reference introduces
        // two non-original mov instructions and changes the EH stack frame.
        if (geometry::squared_distance_xy(
                bullet->position,context->player()->position_ref())<safe_distance_squared) {
            bullet->deactivate();
            return -1;
        }
    }
    return 0;
}
} // namespace th20
