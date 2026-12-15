#include "GameplayProtocol.hpp"
#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
namespace th20 {
void __fastcall cancel_animation_handle_mode2(const SprtID&);
std::int32_t ShotInf::update_targeted_sweep() {
    if (state==player_shot_state::expiring) return 0;
    if (flags.shot_target_view.mode==shot_sweep_mode::seeking) {
        if (!context->enemy_controller()) {
            target=0;
        } else {
            if (!target.get()) {
                FVector position=motion.position_ref();
                auto& list=context->enemy_controller()->enemy_list();
                auto iterator=list.begin();
                auto* finish=list.end();
                for (;iterator.differs(finish);iterator.advance()) {
                    auto* entry=iterator.get();
                    if (entry->node_access()->has_hurtbox() && !entry->node_access()->targeting_disabled()) {
                        if (entry->node_access()->position_ref().y-16.0f<=position.y &&
                            position.y<=entry->node_access()->position_ref().y+16.0f) {
                            if (position.x<=entry->node_access()->position_ref().x-16.0f ||
                                entry->node_access()->position_ref().x+16.0f<=position.x) {
                                flags.shot_target_view.mode=shot_sweep_mode::aligning;
                                cancel_animation_handle_mode2(animation_handle());
                                set_secondary_timer(0), motion.set_speed(0.0f),
                                    sweep_target_position=entry->node_access()->position_ref();
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (flags.shot_target_view.mode==shot_sweep_mode::aligning) {
        auto& clock=secondary_timer_ref();
        if (clock.equals(4)) {
            if (motion.position_x()>sweep_target_position.x) {
                auto& movement=motion; movement.set_angle((-3.1415927f));
            } else {
                auto& movement=motion; movement.set_angle(0.0f);
            }
            { auto& movement=motion;
              movement.set_speed(14.0f), flags.shot_target_view.mode=shot_sweep_mode::sweeping; }
        }
        advance_secondary_timer(1);
    }
    return 0;
}
}
