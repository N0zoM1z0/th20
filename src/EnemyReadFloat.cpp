#include "EnemyController.hpp"
#include "Graphics.hpp"
#include "Bullet.hpp"
#include "Card.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "GameController.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

#include <algorithm>

namespace th20 {

extern const float native_pi_56e0f0, native_negative_one, native_one, native_two;
extern const float native_zero_56e0e8, native_screen_height_128_56cd98;
extern std::int32_t native_starting_mode_5afcfc;

// Whether the game controller being created starts a new game
// (Graphics::new_game). 0x0049C000.
std::int32_t starting_new_game() { return process_graphics.new_game; }

float Motion::vector_38_x() const { return vector_38.x; }
float Motion::vector_38_y() const { return vector_38.y; }
float Motion::motion_heading() const { return vector_direction(vector_38); }

} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::data_field_38_value() const { return data.field_38; }

std::int32_t EnemyCtrlInf::data_field_3c_value() const { return data.field_3c; }

std::int32_t EnemyCtrlInf::data_field_40_value() const { return data.field_40; }

std::uint32_t EnemyCtrlInf::previous_generation() const { return previous_enemy_generation; }

std::int32_t EnemyCtrlInf::visible_enemy_count() {
    std::int32_t count = 0;
    {
        auto& list = enemies;
        auto current = list.begin();
        auto* end = list.end();
        for (; current.differs(end); current.advance()) {
            auto* node = current.get();
            if (!node->node_value()->hud_hidden()) {
                ++count;
            }
        }
    }
    return count;
}

Enemy* EnemyCtrlInf::first_reward_target() {
    // Resolve the first populated slot, not the first handle that still resolves.
    auto target = std::ranges::find_if(data.handles, [](EnemyHandle handle) {
        return handle.get() != 0u;
    });
    return target->resolve();
}

float EnemyInf::read_float(std::int32_t index) {
    switch (index) {
    case -10000: return static_cast<float>(script_random.next() & 0x7fffffffu);
    case -9999: return script_random.unit();
    case -9987: return script_random.signed_unit();
    case -9878: return script_random.next() % 2 ? native_negative_one : native_one;
    case -9998: return script_random.signed_unit() * native_pi_56e0f0;
    case -9997: return position_ref().x;
    case -9996: return position_ref().y;
    case -9995: return state.movements[0].motion.position_x();
    case -9994: return state.movements[0].motion.position_y();
    case -9993: return state.movements[1].motion.position_x();
    case -9992: return state.movements[1].motion.position_y();
    case -9991: return context->player()->position_ref().x;
    case -9990: return context->player()->position_ref().y;
    case -9989: return context->player()->direction_to(position_ref());
    case -9988: return state.timer_a8.fraction();
    case -9986: return static_cast<float>((state.flags.word_04 >> 8) & 1u);
    case -9985: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_0));
    case -9984: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_1));
    case -9983: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_2));
    case -9982: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_3));
    case -9981: return state.counters.script_float_0;
    case -9980: return state.counters.script_float_1;
    case -9979: return state.counters.script_float_2;
    case -9978: return state.counters.script_float_3;
    case -9935: return state.counters.script_float_4;
    case -9934: return state.counters.script_float_5;
    case -9933: return state.counters.script_float_6;
    case -9932: return state.counters.script_float_7;
    case -9943:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_0)) : 0.0f;
    case -9942:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_1)) : 0.0f;
    case -9941:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_2)) : 0.0f;
    case -9940:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_3)) : 0.0f;
    case -9939:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_0 : 0.0f;
    case -9938:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_1 : 0.0f;
    case -9937:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_2 : 0.0f;
    case -9936:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_3 : 0.0f;
    case -9911:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.motion_110.motion_heading() : 0.0f;
    case -9910:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.movements[0].motion.speed() : 0.0f;
    case -9977: return state.motion_110.position_x() - state.motion_c8.position_x();
    case -9976: return state.motion_110.position_y() - state.motion_c8.position_y();
    case -9975: return state.movements[0].motion.vector_38_x();
    case -9974: return state.movements[0].motion.vector_38_y();
    case -9973: return state.movements[1].motion.vector_38_x();
    case -9972: return state.movements[1].motion.vector_38_y();
    case -9971: return static_cast<float>(state.movements[0].motion.angle_ref());
    case -9970: return static_cast<float>(state.movements[1].motion.angle_ref());
    case -9958: return state.motion_110.motion_heading();
    case -9969: return state.movements[0].motion.speed();
    case -9968: return state.movements[1].motion.speed();
    case -9967: return state.movements[0].motion.orbit_radius();
    case -9966: return state.movements[1].motion.orbit_radius();
    case -9965: return context->player()->position_ref().x;
    case -9964: return context->player()->position_ref().y;
    case -9963:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->position_ref().x : 0.0f;
    case -9962:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->position_ref().y : native_screen_height_128_56cd98;
    case -9959: return static_cast<float>(state.field_50);
    case -9885: return static_cast<float>(session.mode());
    case -9957: return 1.0f;
    case -9956: return context->player()->direction_to(state.movements[0].motion.position_ref());
    case -9955: return context->player()->direction_to(state.movements[1].motion.position_ref());
    case -9954: return static_cast<float>(static_cast<std::int32_t>(state.health.get_health()));
    case -9953: return session.mode() == 0 ? native_one : 0.0f;
    case -9952: return session.mode() == 1 ? native_one : 0.0f;
    case -9951: return session.mode() == 2 ? native_one : 0.0f;
    case -9950: return session.mode() == 3 ? native_one : 0.0f;
    case -9949: return static_cast<float>(context->enemy_controller()->data_field_38_value());
    case -9948: return static_cast<float>(context->enemy_controller()->data_field_3c_value());
    case -9947: return static_cast<float>(context->enemy_controller()->data_field_40_value());
    case -9946: return static_cast<float>(context->enemy_controller()->count());
    case -9908: return static_cast<float>(context->enemy_controller()->visible_enemy_count());
    case -9945: return static_cast<float>(context->player_record()->profile_kind());
    case -9944: return geometry::distance_xy(position_ref(), context->player()->position_ref());
    case -9874:
        return !enemy_controller(0)->graze_reward_active() ? native_negative_one :
            geometry::distance_xy(position_ref(), enemy_controller(0)->first_reward_target()->position_ref());
    case -9931: return static_cast<float>(context->enemy_controller()->previous_generation());
    case -9930: return static_cast<float>(context->player_record()->clamped_option_units());
    case -9927:
        return static_cast<float>(static_cast<float>(current_game_controller->restart() == 0) != native_zero_56e0e8 && starting_new_game());
    case -9909: return static_cast<float>(state.identifier_04.get());
    case -9926: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_0));
    case -9925: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_1));
    case -9924: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_2));
    case -9923: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_3));
    case -9922: return context->enemy_controller()->data.counters.script_float_0;
    case -9921: return context->enemy_controller()->data.counters.script_float_1;
    case -9920: return context->enemy_controller()->data.counters.script_float_2;
    case -9919: return context->enemy_controller()->data.counters.script_float_3;
    case -9918: return context->enemy_controller()->data.counters.script_float_4;
    case -9917: return context->enemy_controller()->data.counters.script_float_5;
    case -9916: return context->enemy_controller()->data.counters.script_float_6;
    case -9915: return context->enemy_controller()->data.counters.script_float_7;
    case -9914: return static_cast<float>(state.identifier.get());
    case -9907: return static_cast<float>(session.clamped_field_204());
    case -9906: return static_cast<float>((state.flags.word_04 >> 3) & 1u);
    case -9905: return static_cast<float>(session.clamped_field_1fc());
    case -9899: return static_cast<float>(native_starting_mode_5afcfc);
    case -9898: return static_cast<float>(context->bullet_controller()->count());
    case -9887: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.field_30));
    case -9886: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.field_34));
    case -9884: return player(1 - player_index)->position_ref().x;
    case -9883: return player(1 - player_index)->position_ref().y;
    case -9882: return static_cast<float>(player_index);
    case -9881: return static_cast<float>(player_record(0)->clamped_field_5c());
    case -9880: return static_cast<float>(player_record(0)->field_0c_value()) / native_two;
    case -9879: return static_cast<float>((state.flags.word_08 >> 6) & 1u);
    case -9877: return static_cast<float>(bullet_controller(0)->count());
    case -9876: return static_cast<float>(card(0)->active());
    case -9875: return static_cast<float>(enemy_controller(0)->graze_reward_active());
    default: return 0.0f;
    }
}
