#include "Animation.hpp"
#include "Bullet.hpp"
#include "Card.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "EnemyController.hpp"
#include "GameController.hpp"
#include "GameRandom.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

namespace th20 {

extern std::int32_t native_starting_mode_5afcfc;
std::int32_t native_new_game_state();

// Borrow the native receivers for methods used only by this reader.
struct EnemyMarkedCountView : EnemyController {
    std::int32_t marked_enemy_count();
};

struct EnemyAnimationScriptView : Animation {
    std::int32_t script_index() const;
};
static_assert(sizeof(EnemyMarkedCountView) == sizeof(EnemyController));
static_assert(sizeof(EnemyAnimationScriptView) == sizeof(Animation));

std::int32_t EnemyAnimationScriptView::script_index() const {
    return static_cast<std::int16_t>(base.field_440);
}

std::int32_t EnemyMarkedCountView::marked_enemy_count() {
    std::int32_t count = 0;
    {
        auto& list = enemies;
        auto current = list.begin();
        auto* end = list.end();
        for (; current.differs(end); current.advance()) {
            auto* node = current.get();
            if ((node->node_value()->state.flags.word_04 >> 28) & 1u) {
                ++count;
            }
        }
    }
    return count;
}

// The native casts of conditional x87 results wait for floating-point exceptions.
#pragma float_control(push)
#pragma float_control(except, on)
} // namespace th20

using namespace th20;

std::int32_t EnemyInf::read_integer(std::int32_t index) {
    switch (index) {
    case -10000: return script_random.next() & 0x7fffffffu;
    case -9999: return static_cast<std::int32_t>(script_random.unit());
    case -9987: return static_cast<std::int32_t>(script_random.signed_unit());
    case -9878: return script_random.next() % 2 ? -1 : 1;
    case -9997: return static_cast<std::int32_t>(position_ref().x);
    case -9996: return static_cast<std::int32_t>(position_ref().y);
    case -9995: return static_cast<std::int32_t>(state.movements[0].motion.position_x());
    case -9994: return static_cast<std::int32_t>(state.movements[0].motion.position_y());
    case -9993: return static_cast<std::int32_t>(state.movements[1].motion.position_x());
    case -9992: return static_cast<std::int32_t>(state.movements[1].motion.position_y());
    case -9991: return static_cast<std::int32_t>(context->player()->position_ref().x);
    case -9990: return static_cast<std::int32_t>(context->player()->position_ref().y);
    case -9988: return state.timer_a8;
    case -9986: return (state.flags.word_04 >> 8) & 1u;
    case -9977: return static_cast<std::int32_t>(state.motion_110.position_x() - state.motion_c8.position_x());
    case -9976: return static_cast<std::int32_t>(state.motion_110.position_y() - state.motion_c8.position_y());
    case -9975: return static_cast<std::int32_t>(state.movements[0].motion.vector_38_x());
    case -9974: return static_cast<std::int32_t>(state.movements[0].motion.vector_38_y());
    case -9973: return static_cast<std::int32_t>(state.movements[1].motion.vector_38_x());
    case -9972: return static_cast<std::int32_t>(state.movements[1].motion.vector_38_y());
    case -9971: return static_cast<std::int32_t>(static_cast<float>(state.movements[0].motion.angle_ref()));
    case -9970: return static_cast<std::int32_t>(static_cast<float>(state.movements[1].motion.angle_ref()));
    case -9958: return static_cast<std::int32_t>(state.motion_110.motion_heading());
    case -9969: return static_cast<std::int32_t>(state.movements[0].motion.speed());
    case -9968: return static_cast<std::int32_t>(state.movements[1].motion.speed());
    case -9967: return static_cast<std::int32_t>(state.movements[0].motion.orbit_radius());
    case -9966: return static_cast<std::int32_t>(state.movements[1].motion.orbit_radius());
    case -9965: return static_cast<std::int32_t>(context->player()->position_ref().x);
    case -9964: return static_cast<std::int32_t>(context->player()->position_ref().y);
    case -9963: return static_cast<std::int32_t>(context->enemy_controller()->selected(0)->position_ref().x);
    case -9962: return static_cast<std::int32_t>(context->enemy_controller()->selected(0)->position_ref().y);
    case -9961:
        return reinterpret_cast<EnemyAnimationScriptView*>(state.animations[0].handle.resolve())->script_index();
    case -9959: return state.field_50;
    case -9885: return session.mode();
    case -9954: return state.health.get_health();
    case -9953: return session.mode() == 0 ? 1 : 0;
    case -9952: return session.mode() == 1 ? 1 : 0;
    case -9951: return session.mode() == 2 ? 1 : 0;
    case -9950: return session.mode() == 3 ? 1 : 0;
    case -9949: return context->enemy_controller()->data_field_38_value();
    case -9948: return context->enemy_controller()->data_field_3c_value();
    case -9947: return context->enemy_controller()->data_field_40_value();
    case -9946: return context->enemy_controller()->count();
    case -9908: return context->enemy_controller()->visible_enemy_count();
    case -9889: return static_cast<EnemyMarkedCountView*>(context->enemy_controller())->marked_enemy_count();
    case -9945: return context->player_record()->profile_kind();
    case -9944: return static_cast<std::int32_t>(geometry::distance_xy(position_ref(), context->player()->position_ref()));
    case -9874:
        return !enemy_controller(0)->graze_reward_active() ? -1 :
            static_cast<std::int32_t>(geometry::distance_xy(position_ref(), enemy_controller(0)->first_reward_target()->position_ref()));
    case -9931: return context->enemy_controller()->previous_generation();
    case -9930: return context->player_record()->clamped_option_units();
    case -9927: return current_game_controller->restart() == 0 && native_new_game_state();
    case -9943:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_0 : 0;
    case -9942:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_1 : 0;
    case -9941:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_2 : 0;
    case -9940:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_3 : 0;
    case -9939:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_0) : 0;
    case -9938:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_1) : 0;
    case -9937:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_2) : 0;
    case -9936:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_3) : 0;
    case -9911:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.motion_110.motion_heading()) : 0;
    case -9910:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.movements[0].motion.speed()) : 0;
    case -9909: return state.identifier_04.get();
    case -9985: return state.counters.script_integer_0;
    case -9984: return state.counters.script_integer_1;
    case -9983: return state.counters.script_integer_2;
    case -9982: return state.counters.script_integer_3;
    case -9981: return static_cast<std::int32_t>(state.counters.script_float_0);
    case -9980: return static_cast<std::int32_t>(state.counters.script_float_1);
    case -9979: return static_cast<std::int32_t>(state.counters.script_float_2);
    case -9978: return static_cast<std::int32_t>(state.counters.script_float_3);
    case -9935: return static_cast<std::int32_t>(state.counters.script_float_4);
    case -9934: return static_cast<std::int32_t>(state.counters.script_float_5);
    case -9933: return static_cast<std::int32_t>(state.counters.script_float_6);
    case -9932: return static_cast<std::int32_t>(state.counters.script_float_7);
    case -9926: return context->enemy_controller()->data.counters.script_integer_0;
    case -9925: return context->enemy_controller()->data.counters.script_integer_1;
    case -9924: return context->enemy_controller()->data.counters.script_integer_2;
    case -9923: return context->enemy_controller()->data.counters.script_integer_3;
    case -9922: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_0);
    case -9921: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_1);
    case -9920: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_2);
    case -9919: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_3);
    case -9918: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_4);
    case -9917: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_5);
    case -9916: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_6);
    case -9915: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_7);
    case -9914: return state.identifier.get();
    case -9907: return session.clamped_field_204();
    case -9957: return 1;
    case -9906: return (state.flags.word_04 >> 3) & 1u;
    case -9905: return session.clamped_field_1fc();
    case -9904: return player_table().clamped_field_208();
    case -9899: return native_starting_mode_5afcfc;
    case -9898: return context->bullet_controller()->count();
    case -9897: return 0;
    case -9896: return context->enemy_controller()->field_e0;
    case -9895: return enemy_script_globals[0];
    case -9894: return enemy_script_globals[1];
    case -9893: return enemy_script_globals[2];
    case -9892: {
        return enemy_script_globals[3];
    }
    // The original case retains its redundant switch terminator.
    break;
    case -9887: return context->enemy_controller()->data.field_30;
    case -9886: return context->enemy_controller()->data.field_34;
    case -9884: return static_cast<std::int32_t>(player(1 - player_index)->position_ref().x);
    case -9883: return static_cast<std::int32_t>(player(1 - player_index)->position_ref().y);
    case -9882: return player_index;
    case -9881: return player_record(0)->clamped_field_5c();
    case -9880: return player_record(0)->field_0c_value() / 2;
    case -9879: return (state.flags.word_08 >> 6) & 1u;
    case -9877: return bullet_controller(0)->count();
    case -9876: return card(0)->active();
    case -9875: return enemy_controller(0)->graze_reward_active();
    }
    return 0;
}

namespace th20 {
#pragma float_control(pop)

} // namespace th20
