// Original complete 662-byte game-owned Bullet cancellation path. Genuine
// SprtID return objects, distinct handle-mode forwarders, actual
// context effects, positional sound, item drops and float Timer assignments.
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Bullet.hpp"
#include "Animation.hpp"
#include "ItemResourceOwners.hpp"
#include "SprtCtrlInf.hpp"
#include "ClockScalar.hpp"
#include "SoundInf.hpp"

namespace th20 {

void __fastcall cancel_animation_handle(const SprtID& handle);
void __fastcall interrupt_handle_label3(const SprtID& handle);

std::int32_t Bullet::cancel(std::int32_t mode) {
    const std::int32_t original_view=view_index;
    current_animation_pool->select_view(view_index);
    animation->activate_display(1);
    cancel_animation_handle(animation_handle);
    if (((flags.bits >> bullet_flag::frozen_bit)&1u)==0) {
        if (cancel_script>=0) {
            BulletInf* owner=context->bullet_controller();
            SprtGroupInf* file=context->bullet_controller()->animation_file();
            const std::int32_t script_id=cancel_script;
            const std::uint32_t value=file->spawn("bullet",script_id,position,0.0f,-1,nullptr).value;
            const std::uint32_t handle_copy=value;
            const std::int32_t index_copy=index;
            owner->store_cancel_handle(index_copy,handle_copy);
            if (((flags.bits >> bullet_flag::effect_mode_bit)&3u)==1) {
                interrupt_handle_label3(context->bullet_controller()->get_cancel_handle(index));
            }
            if (((flags.bits >> bullet_flag::effect_mode_bit)&3u)==2) {
                EffectParameters parameters;
                parameters.position=position;
                parameters.position.z=0.0f;
                parameters.color.value=color.value;
                context->effect_info()->spawn_effect(4,parameters,0);
            }
        }
        process_sound.request_effect_at(sound_effect::bullet_cancel,position.x);
        cancel_drops(position,mode);
    }
    position += (velocity * static_cast<float>(default_timer_clock)) / 2.0f;
    state=bullet_state::cancelled;
    time_scale = 1.0f;
    secondary_time_scale = 1.0f;
    state_timer=0;
    current_animation_pool->select_view(original_view);
    return 0;
}
}
