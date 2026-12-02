#include "PlayerStorage.hpp"
#include "EnemyController.hpp"
namespace th20 {
extern const float native_negative_pi;
void __fastcall cancel_animation_handle_mode2(const AnimationHandle&);
std::int32_t PlayerShot::update_targeted_sweep() {
    if (field_9c==2) return 0;
    if (flags_3c.shot_target_view.mode==0) {
        if (!context->enemy_controller()) {
            handle_a0=0;
        } else {
            if (!handle_a0.get()) {
                Vector3 position=motion.position_ref();
                auto& list=context->enemy_controller()->enemy_list();
                auto iterator=list.begin();
                auto* finish=list.end();
                for (;iterator.differs(finish);iterator.advance()) {
                    auto* entry=iterator.get();
                    if (entry->node_access()->hud_flag0_clear() && !entry->node_access()->targeting_disabled()) {
                        if (entry->node_access()->position_ref().y-16.0f<=position.y &&
                            position.y<=entry->node_access()->position_ref().y+16.0f) {
                            if (position.x<=entry->node_access()->position_ref().x-16.0f ||
                                entry->node_access()->position_ref().x+16.0f<=position.x) {
                                flags_3c.shot_target_view.mode=1;
                                cancel_animation_handle_mode2(animation_handle());
                                set_secondary_timer(0), motion.set_speed(0.0f),
                                    vector_100=entry->node_access()->position_ref();
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (flags_3c.shot_target_view.mode==1) {
        auto& clock=secondary_timer_ref();
        if (clock.equals(4)) {
            if (motion.position_x()>vector_100.x) {
                auto& movement=motion; movement.set_angle(native_negative_pi);
            } else {
                auto& movement=motion; movement.set_angle(0.0f);
            }
            { auto& movement=motion;
              movement.set_speed(14.0f), flags_3c.shot_target_view.mode=2; }
        }
        advance_secondary_timer(1);
    }
    return 0;
}
}
