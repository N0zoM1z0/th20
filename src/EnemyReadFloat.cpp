#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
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

extern std::int32_t achievement_stage_mode;

// Whether the game controller being created starts a new game
// (Graphics::new_game). 0x0049C000.
std::int32_t starting_new_game() { return process_graphics.new_game; }

float Motion::motion_x() const { return mode_vector.x; }
float Motion::motion_y() const { return mode_vector.y; }
float Motion::motion_heading() const { return vector_direction(mode_vector); }

} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::miss_count_value() const { return data.miss_count; }

std::int32_t EnemyCtrlInf::bomb_count_value() const { return data.bomb_count; }

std::int32_t EnemyCtrlInf::capture_eligible_value() const { return data.capture_eligible; }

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

EnemyInf* EnemyCtrlInf::first_reward_target() {
    // Resolve the first populated slot, not the first handle that still resolves.
    auto target = std::ranges::find_if(data.handles, [](EnemyHandle handle) {
        return handle.get() != 0u;
    });
    return target->resolve();
}

float EnemyInf::read_float(std::int32_t index) {
    switch (index) {
    case ecl_variable::random_int: return static_cast<float>(script_random.next() & 0x7fffffffu);
    case ecl_variable::random_float: return script_random.unit();
    case ecl_variable::random_float_signed: return script_random.signed_unit();
    case ecl_variable::random_sign: return script_random.next() % 2 ? (-1.0f) : 1.0f;
    case ecl_variable::random_angle: return script_random.signed_unit() * 3.1415927f;
    case ecl_variable::enemy_x: return position_ref().x;
    case ecl_variable::enemy_y: return position_ref().y;
    case ecl_variable::absolute_x: return state.movements[0].motion.position_x();
    case ecl_variable::absolute_y: return state.movements[0].motion.position_y();
    case ecl_variable::relative_x: return state.movements[1].motion.position_x();
    case ecl_variable::relative_y: return state.movements[1].motion.position_y();
    case ecl_variable::player_x: return context->player()->position_ref().x;
    case ecl_variable::player_y: return context->player()->position_ref().y;
    case ecl_variable::angle_to_player: return context->player()->direction_to(position_ref());
    case ecl_variable::phase_time: return state.phase_timer.fraction();
    case ecl_variable::phase_timed_out: return static_cast<float>((state.flags.state_word >> enemy_state_flag::phase_timed_out_bit) & 1u);
    case ecl_variable::int_var0: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_0));
    case ecl_variable::int_var1: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_1));
    case ecl_variable::int_var2: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_2));
    case ecl_variable::int_var3: return static_cast<float>(static_cast<std::int32_t>(state.counters.script_integer_3));
    case ecl_variable::float_var0: return state.counters.script_float_0;
    case ecl_variable::float_var1: return state.counters.script_float_1;
    case ecl_variable::float_var2: return state.counters.script_float_2;
    case ecl_variable::float_var3: return state.counters.script_float_3;
    case ecl_variable::float_var4: return state.counters.script_float_4;
    case ecl_variable::float_var5: return state.counters.script_float_5;
    case ecl_variable::float_var6: return state.counters.script_float_6;
    case ecl_variable::float_var7: return state.counters.script_float_7;
    case ecl_variable::boss0_int_var0:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_0)) : 0.0f;
    case ecl_variable::boss0_int_var1:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_1)) : 0.0f;
    case ecl_variable::boss0_int_var2:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_2)) : 0.0f;
    case ecl_variable::boss0_int_var3:
        return context->enemy_controller()->selected(0) ?
            static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->selected(0)->state.counters.script_integer_3)) : 0.0f;
    case ecl_variable::boss0_float_var0:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_0 : 0.0f;
    case ecl_variable::boss0_float_var1:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_1 : 0.0f;
    case ecl_variable::boss0_float_var2:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_2 : 0.0f;
    case ecl_variable::boss0_float_var3:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.counters.script_float_3 : 0.0f;
    case ecl_variable::boss0_velocity_angle:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.combined_motion.motion_heading() : 0.0f;
    case ecl_variable::boss0_absolute_speed:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->state.movements[0].motion.speed() : 0.0f;
    case ecl_variable::frame_delta_x: return state.combined_motion.position_x() - state.previous_motion.position_x();
    case ecl_variable::frame_delta_y: return state.combined_motion.position_y() - state.previous_motion.position_y();
    case ecl_variable::absolute_velocity_x: return state.movements[0].motion.motion_x();
    case ecl_variable::absolute_velocity_y: return state.movements[0].motion.motion_y();
    case ecl_variable::relative_velocity_x: return state.movements[1].motion.motion_x();
    case ecl_variable::relative_velocity_y: return state.movements[1].motion.motion_y();
    case ecl_variable::absolute_angle: return static_cast<float>(state.movements[0].motion.angle_ref());
    case ecl_variable::relative_angle: return static_cast<float>(state.movements[1].motion.angle_ref());
    case ecl_variable::velocity_angle: return state.combined_motion.motion_heading();
    case ecl_variable::absolute_speed: return state.movements[0].motion.speed();
    case ecl_variable::relative_speed: return state.movements[1].motion.speed();
    case ecl_variable::absolute_radius: return state.movements[0].motion.orbit_radius();
    case ecl_variable::relative_radius: return state.movements[1].motion.orbit_radius();
    case ecl_variable::player_x_alt: return context->player()->position_ref().x;
    case ecl_variable::player_y_alt: return context->player()->position_ref().y;
    case ecl_variable::boss0_x:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->position_ref().x : 0.0f;
    case ecl_variable::boss0_y:
        return context->enemy_controller()->selected(0) ? context->enemy_controller()->selected(0)->position_ref().y : 128.0f;
    case ecl_variable::difficulty: return static_cast<float>(state.difficulty);
    case ecl_variable::game_difficulty: return static_cast<float>(session.mode());
    case ecl_variable::constant_one: return 1.0f;
    case ecl_variable::absolute_angle_to_player: return context->player()->direction_to(state.movements[0].motion.position_ref());
    case ecl_variable::relative_angle_to_player: return context->player()->direction_to(state.movements[1].motion.position_ref());
    case ecl_variable::enemy_health: return static_cast<float>(static_cast<std::int32_t>(state.health.get_health()));
    case ecl_variable::is_easy: return session.mode() == difficulty::easy ? 1.0f : 0.0f;
    case ecl_variable::is_normal: return session.mode() == difficulty::normal ? 1.0f : 0.0f;
    case ecl_variable::is_hard: return session.mode() == difficulty::hard ? 1.0f : 0.0f;
    case ecl_variable::is_lunatic: return session.mode() == difficulty::lunatic ? 1.0f : 0.0f;
    case ecl_variable::miss_count: return static_cast<float>(context->enemy_controller()->miss_count_value());
    case ecl_variable::bomb_count: return static_cast<float>(context->enemy_controller()->bomb_count_value());
    case ecl_variable::capture_eligible: return static_cast<float>(context->enemy_controller()->capture_eligible_value());
    case ecl_variable::enemy_count: return static_cast<float>(context->enemy_controller()->count());
    case ecl_variable::damageable_enemy_count: return static_cast<float>(context->enemy_controller()->visible_enemy_count());
    case ecl_variable::player_character: return static_cast<float>(context->player_record()->profile_kind());
    case ecl_variable::player_distance: return geometry::distance_xy(position_ref(), context->player()->position_ref());
    case ecl_variable::side0_boss_distance:
        return !enemy_controller(0)->graze_reward_active() ? (-1.0f) :
            geometry::distance_xy(position_ref(), enemy_controller(0)->first_reward_target()->position_ref());
    case ecl_variable::previous_enemy_generation: return static_cast<float>(context->enemy_controller()->previous_generation());
    case ecl_variable::player_power: return static_cast<float>(context->player_record()->clamped_option_units());
    case ecl_variable::new_game_start:
        return static_cast<float>(static_cast<float>(current_game_controller->replay_mode_value() == replay_mode::recording) != 0.0f && starting_new_game());
    case ecl_variable::parent_enemy_id: return static_cast<float>(state.parent_identifier.get());
    case ecl_variable::shared_int_var0: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_0));
    case ecl_variable::shared_int_var1: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_1));
    case ecl_variable::shared_int_var2: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_2));
    case ecl_variable::shared_int_var3: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.counters.script_integer_3));
    case ecl_variable::shared_float_var0: return context->enemy_controller()->data.counters.script_float_0;
    case ecl_variable::shared_float_var1: return context->enemy_controller()->data.counters.script_float_1;
    case ecl_variable::shared_float_var2: return context->enemy_controller()->data.counters.script_float_2;
    case ecl_variable::shared_float_var3: return context->enemy_controller()->data.counters.script_float_3;
    case ecl_variable::shared_float_var4: return context->enemy_controller()->data.counters.script_float_4;
    case ecl_variable::shared_float_var5: return context->enemy_controller()->data.counters.script_float_5;
    case ecl_variable::shared_float_var6: return context->enemy_controller()->data.counters.script_float_6;
    case ecl_variable::shared_float_var7: return context->enemy_controller()->data.counters.script_float_7;
    case ecl_variable::enemy_id: return static_cast<float>(state.identifier.get());
    case ecl_variable::practice_spell: return static_cast<float>(session.clamped_practice_spell());
    case ecl_variable::spawn_mirrored: return static_cast<float>((state.flags.state_word >> enemy_state_flag::spawn_mirrored_bit) & 1u);
    case ecl_variable::chapter: return static_cast<float>(session.clamped_chapter());
    case ecl_variable::achievement_mode: return static_cast<float>(achievement_stage_mode);
    case ecl_variable::bullet_count: return static_cast<float>(context->bullet_controller()->count());
    case ecl_variable::unwritten_value_a: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.unwritten_script_value_a));
    case ecl_variable::unwritten_value_b: return static_cast<float>(static_cast<std::int32_t>(context->enemy_controller()->data.unwritten_script_value_b));
    case ecl_variable::opponent_player_x: return player(1 - player_index)->position_ref().x;
    case ecl_variable::opponent_player_y: return player(1 - player_index)->position_ref().y;
    case ecl_variable::player_side: return static_cast<float>(player_index);
    case ecl_variable::stone_gauge: return static_cast<float>(player_record(0)->clamped_stone_gauge());
    case ecl_variable::main_stone_color: return static_cast<float>(player_record(0)->main_stone_value()) / 2.0f;
    case ecl_variable::on_screen: return static_cast<float>((state.flags.extra_state_word >> enemy_extra_flag::on_screen_bit) & 1u);
    case ecl_variable::side0_bullet_count: return static_cast<float>(bullet_controller(0)->count());
    case ecl_variable::side0_card_active: return static_cast<float>(card(0)->active());
    case ecl_variable::side0_boss_present: return static_cast<float>(enemy_controller(0)->graze_reward_active());
    default: return 0.0f;
    }
}
