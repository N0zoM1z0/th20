#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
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

extern std::int32_t achievement_stage_mode;
std::int32_t starting_new_game();

std::int32_t SprtInf::script_id_value() const {
    return static_cast<std::int16_t>(base.script_id);
}

// Casts of conditional x87 results wait for floating-point exceptions.
#pragma float_control(push)
#pragma float_control(except, on)
} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::marked_enemy_count() {
    std::int32_t count = 0;
    {
        auto& list = enemies;
        auto current = list.begin();
        auto* end = list.end();
        for (; current.differs(end); current.advance()) {
            auto* node = current.get();
            if ((node->node_value()->state.flags.state_word >> enemy_state_flag::counted_as_marked_bit) & 1u) {
                ++count;
            }
        }
    }
    return count;
}


std::int32_t EnemyInf::read_integer(std::int32_t index) {
    switch (index) {
    case ecl_variable::random_int: return script_random.next() & 0x7fffffffu;
    case ecl_variable::random_float: return static_cast<std::int32_t>(script_random.unit());
    case ecl_variable::random_float_signed: return static_cast<std::int32_t>(script_random.signed_unit());
    case ecl_variable::random_sign: return script_random.next() % 2 ? -1 : 1;
    case ecl_variable::enemy_x: return static_cast<std::int32_t>(position_ref().x);
    case ecl_variable::enemy_y: return static_cast<std::int32_t>(position_ref().y);
    case ecl_variable::absolute_x: return static_cast<std::int32_t>(state.movements[0].motion.position_x());
    case ecl_variable::absolute_y: return static_cast<std::int32_t>(state.movements[0].motion.position_y());
    case ecl_variable::relative_x: return static_cast<std::int32_t>(state.movements[1].motion.position_x());
    case ecl_variable::relative_y: return static_cast<std::int32_t>(state.movements[1].motion.position_y());
    case ecl_variable::player_x: return static_cast<std::int32_t>(context->player()->position_ref().x);
    case ecl_variable::player_y: return static_cast<std::int32_t>(context->player()->position_ref().y);
    case ecl_variable::phase_time: return state.phase_timer;
    case ecl_variable::phase_timed_out: return (state.flags.state_word >> enemy_state_flag::phase_timed_out_bit) & 1u;
    case ecl_variable::frame_delta_x: return static_cast<std::int32_t>(state.combined_motion.position_x() - state.previous_motion.position_x());
    case ecl_variable::frame_delta_y: return static_cast<std::int32_t>(state.combined_motion.position_y() - state.previous_motion.position_y());
    case ecl_variable::absolute_velocity_x: return static_cast<std::int32_t>(state.movements[0].motion.motion_x());
    case ecl_variable::absolute_velocity_y: return static_cast<std::int32_t>(state.movements[0].motion.motion_y());
    case ecl_variable::relative_velocity_x: return static_cast<std::int32_t>(state.movements[1].motion.motion_x());
    case ecl_variable::relative_velocity_y: return static_cast<std::int32_t>(state.movements[1].motion.motion_y());
    case ecl_variable::absolute_angle: return static_cast<std::int32_t>(static_cast<float>(state.movements[0].motion.angle_ref()));
    case ecl_variable::relative_angle: return static_cast<std::int32_t>(static_cast<float>(state.movements[1].motion.angle_ref()));
    case ecl_variable::velocity_angle: return static_cast<std::int32_t>(state.combined_motion.motion_heading());
    case ecl_variable::absolute_speed: return static_cast<std::int32_t>(state.movements[0].motion.speed());
    case ecl_variable::relative_speed: return static_cast<std::int32_t>(state.movements[1].motion.speed());
    case ecl_variable::absolute_radius: return static_cast<std::int32_t>(state.movements[0].motion.orbit_radius());
    case ecl_variable::relative_radius: return static_cast<std::int32_t>(state.movements[1].motion.orbit_radius());
    case ecl_variable::player_x_alt: return static_cast<std::int32_t>(context->player()->position_ref().x);
    case ecl_variable::player_y_alt: return static_cast<std::int32_t>(context->player()->position_ref().y);
    case ecl_variable::boss0_x: return static_cast<std::int32_t>(context->enemy_controller()->selected(0)->position_ref().x);
    case ecl_variable::boss0_y: return static_cast<std::int32_t>(context->enemy_controller()->selected(0)->position_ref().y);
    case ecl_variable::main_animation_script_id:
        return state.animations[0].handle.resolve()->script_id_value();
    case ecl_variable::difficulty: return state.difficulty;
    case ecl_variable::game_difficulty: return session.mode();
    case ecl_variable::enemy_health: return state.health.get_health();
    case ecl_variable::is_easy: return session.mode() == difficulty::easy ? 1 : 0;
    case ecl_variable::is_normal: return session.mode() == difficulty::normal ? 1 : 0;
    case ecl_variable::is_hard: return session.mode() == difficulty::hard ? 1 : 0;
    case ecl_variable::is_lunatic: return session.mode() == difficulty::lunatic ? 1 : 0;
    case ecl_variable::miss_count: return context->enemy_controller()->miss_count_value();
    case ecl_variable::bomb_count: return context->enemy_controller()->bomb_count_value();
    case ecl_variable::capture_eligible: return context->enemy_controller()->capture_eligible_value();
    case ecl_variable::enemy_count: return context->enemy_controller()->count();
    case ecl_variable::damageable_enemy_count: return context->enemy_controller()->visible_enemy_count();
    case ecl_variable::marked_enemy_count: return context->enemy_controller()->marked_enemy_count();
    case ecl_variable::player_character: return context->player_record()->profile_kind();
    case ecl_variable::player_distance: return static_cast<std::int32_t>(geometry::distance_xy(position_ref(), context->player()->position_ref()));
    case ecl_variable::side0_boss_distance:
        return !enemy_controller(0)->graze_reward_active() ? -1 :
            static_cast<std::int32_t>(geometry::distance_xy(position_ref(), enemy_controller(0)->first_reward_target()->position_ref()));
    case ecl_variable::previous_enemy_generation: return context->enemy_controller()->previous_generation();
    case ecl_variable::player_power: return context->player_record()->clamped_option_units();
    case ecl_variable::new_game_start: return current_game_controller->replay_mode_value() == replay_mode::recording && starting_new_game();
    case ecl_variable::boss0_int_var0:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_0 : 0;
    case ecl_variable::boss0_int_var1:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_1 : 0;
    case ecl_variable::boss0_int_var2:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_2 : 0;
    case ecl_variable::boss0_int_var3:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_integer_3 : 0;
    case ecl_variable::boss0_float_var0:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_0) : 0;
    case ecl_variable::boss0_float_var1:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_1) : 0;
    case ecl_variable::boss0_float_var2:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_2) : 0;
    case ecl_variable::boss0_float_var3:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_float_3) : 0;
    case ecl_variable::boss0_velocity_angle:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.combined_motion.motion_heading()) : 0;
    case ecl_variable::boss0_absolute_speed:
        return context->enemy_controller()->selected(0) ? static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.movements[0].motion.speed()) : 0;
    case ecl_variable::parent_enemy_id: return state.parent_identifier.get();
    case ecl_variable::int_var0: return state.counters.script_integer_0;
    case ecl_variable::int_var1: return state.counters.script_integer_1;
    case ecl_variable::int_var2: return state.counters.script_integer_2;
    case ecl_variable::int_var3: return state.counters.script_integer_3;
    case ecl_variable::float_var0: return static_cast<std::int32_t>(state.counters.script_float_0);
    case ecl_variable::float_var1: return static_cast<std::int32_t>(state.counters.script_float_1);
    case ecl_variable::float_var2: return static_cast<std::int32_t>(state.counters.script_float_2);
    case ecl_variable::float_var3: return static_cast<std::int32_t>(state.counters.script_float_3);
    case ecl_variable::float_var4: return static_cast<std::int32_t>(state.counters.script_float_4);
    case ecl_variable::float_var5: return static_cast<std::int32_t>(state.counters.script_float_5);
    case ecl_variable::float_var6: return static_cast<std::int32_t>(state.counters.script_float_6);
    case ecl_variable::float_var7: return static_cast<std::int32_t>(state.counters.script_float_7);
    case ecl_variable::shared_int_var0: return context->enemy_controller()->data.counters.script_integer_0;
    case ecl_variable::shared_int_var1: return context->enemy_controller()->data.counters.script_integer_1;
    case ecl_variable::shared_int_var2: return context->enemy_controller()->data.counters.script_integer_2;
    case ecl_variable::shared_int_var3: return context->enemy_controller()->data.counters.script_integer_3;
    case ecl_variable::shared_float_var0: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_0);
    case ecl_variable::shared_float_var1: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_1);
    case ecl_variable::shared_float_var2: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_2);
    case ecl_variable::shared_float_var3: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_3);
    case ecl_variable::shared_float_var4: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_4);
    case ecl_variable::shared_float_var5: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_5);
    case ecl_variable::shared_float_var6: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_6);
    case ecl_variable::shared_float_var7: return static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_float_7);
    case ecl_variable::enemy_id: return state.identifier.get();
    case ecl_variable::practice_spell: return session.clamped_practice_spell();
    case ecl_variable::constant_one: return 1;
    case ecl_variable::spawn_mirrored: return (state.flags.state_word >> enemy_state_flag::spawn_mirrored_bit) & 1u;
    case ecl_variable::chapter: return session.clamped_chapter();
    case ecl_variable::total_miss_count: return player_table().clamped_miss_count();
    case ecl_variable::achievement_mode: return achievement_stage_mode;
    case ecl_variable::bullet_count: return context->bullet_controller()->count();
    case ecl_variable::constant_zero: return 0;
    case ecl_variable::shared_script_word: return context->enemy_controller()->script_shared_word;
    case ecl_variable::global_int_var0: return enemy_script_globals[0];
    case ecl_variable::global_int_var1: return enemy_script_globals[1];
    case ecl_variable::global_int_var2: return enemy_script_globals[2];
    case ecl_variable::global_int_var3: {
        return enemy_script_globals[3];
    }
    // This case keeps an unreachable break after its return.
    break;
    case ecl_variable::unwritten_value_a: return context->enemy_controller()->data.unwritten_script_value_a;
    case ecl_variable::unwritten_value_b: return context->enemy_controller()->data.unwritten_script_value_b;
    case ecl_variable::opponent_player_x: return static_cast<std::int32_t>(player(1 - player_index)->position_ref().x);
    case ecl_variable::opponent_player_y: return static_cast<std::int32_t>(player(1 - player_index)->position_ref().y);
    case ecl_variable::player_side: return player_index;
    case ecl_variable::stone_gauge: return player_record(0)->clamped_stone_gauge();
    case ecl_variable::main_stone_color: return player_record(0)->main_stone_value() / 2;
    case ecl_variable::on_screen: return (state.flags.extra_state_word >> enemy_extra_flag::on_screen_bit) & 1u;
    case ecl_variable::side0_bullet_count: return bullet_controller(0)->count();
    case ecl_variable::side0_card_active: return card(0)->active();
    case ecl_variable::side0_boss_present: return enemy_controller(0)->graze_reward_active();
    }
    return 0;
}

namespace th20 {
#pragma float_control(pop)

} // namespace th20
