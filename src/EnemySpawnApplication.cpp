#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
#include "Session.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "ItemResourceOwners.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "SoundInf.hpp"
#include "WeaponStoneInfo.hpp"
#include "CollisionGeometry.hpp"

using namespace th20;

int EnemyInf::apply_spawn(const EnemySpawn& parameters) {
    spawn_parameters = parameters;
    auto& movements = state.movements;
    movements.resize(1);
    auto& active_movements = state.movements;
    active_movements[0].motion.set_position(parameters.position);
    auto& identifier = state.spawn_identifier;
    identifier = parameters.identifier;
    auto& health = state.health;
    health.set_health(parameters.health);
    auto& initial_health = state.health;
    initial_health.set_initial(parameters.health);
    auto& phase_health = state.health;
    phase_health.set_phase(parameters.health);
    auto& pattern = state.pattern;
    pattern.set_base_kind(parameters.base_pattern_kind);
    state.flags.state_bits.spawn_mirrored = parameters.mirrored;
    state.difficulty = session.mode();
    if (state.difficulty < 4)
        main.rank = static_cast<std::uint8_t>(1u << state.difficulty);
    else main.rank = ecl_rank_flag::normal;
    state.counters = parameters.script_variables;
    state.invulnerable_timer = 2;
    state.flags.state_bits.viewport_relative = parameters.flags.bits & enemy_spawn_flag::viewport_relative;
    state.clear_group = 0;
    state.parent_identifier = parameters.parent_identifier;
    if (parameters.health >= 1000) state.flags.state_word |= enemy_state_flag::low_health_warning;
    state.section = session.clamped_chapter();
    tick();
    if ((state.flags.state_word >> enemy_state_flag::boss_bit) & 1u) {
        auto value = state.pattern.base_kind_value();
        auto& updated_pattern = state.pattern;
        updated_pattern.set_base_kind(value);
    }
    state.defeat_sound = (state.identifier.get() & 1u) + 3;
    if (state.defeat_effect_script == 0) {
        state.defeat_effect_script = 37;
        if (state.main_animation_file == 2) switch (state.main_animation_script) {
        case 0: case 20: case 59: case 62: case 104: state.defeat_effect_script = 37; break;
        case 5: case 25: case 53: case 94: state.defeat_effect_script = 33; break;
        case 15: case 109: state.defeat_effect_script = 45; break;
        case 10: case 56: case 99: state.defeat_effect_script = 41; break;
        case 30: state.defeat_effect_script = 51; break;
        case 35: state.defeat_effect_script = 50; break;
        case 40: state.defeat_effect_script = 49; break;
        }
        state.defeat_effect_file = 1;
    }
    return 0;
}

std::int32_t EnemyInf::defeat() {
    {
        auto& list = children;
        for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
            auto* link = it.get();
            link->node_value()->defeat();
            auto& child_flags = link->node_value()->state.flags.state_word;
            child_flags |= enemy_state_flag::marked_for_release;
        }
    }
    parent_link.detach();
    if (state.defeat_sound >= 0) {
        const float x = state.combined_motion.position_x();
        const auto sound = state.defeat_sound;
        process_sound.request_effect_at(sound, x);
    }
    const auto distance = geometry::squared_distance_xy(state.damage_source, position_ref());
    float direction;
    if (0.2f * 0.2f > distance) direction = -3.1415927410125732f / 2.0f;
    else direction = geometry::direction_xy(state.damage_source, position_ref());
    if (state.defeat_effect_script >= 0) {
        auto* effects = context->effect_info();
        auto* file = animation_file(state.defeat_effect_file);
        auto& origin = position_ref();
        const auto script = state.defeat_effect_script;
        const auto handle = file->spawn(nullptr, script, origin, direction, -1, nullptr).value;
        effects->publish_handle(handle);
    }
    auto* controller = context->enemy_controller();
    controller->set_last_defeat_direction(direction);
    auto& drops = state.pattern;
    const auto mark = bomb_drop_disabled();
    auto& origin = position_ref();
    drops.drop(origin, mark);
    if (damage_marked()) {
        auto* feedback = player(0)->feedback_value();
        const auto update = state.defeat_feedback_amount;
        feedback->record_hit(update);
        const std::int32_t multipliers[10]{100,150,200,250,300,400,500,600,700,800};
        const auto multiplier = multipliers[player(0)->feedback_value()->count_value() >= 10
            ? 9 : player(0)->feedback_value()->count_value()];
        const auto reward = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.defeat_reward)
            * static_cast<std::uint32_t>(multiplier)) / 100;
        auto* record = player_record(0);
        record->add_point_value_bonus(reward);
        if (!stone_enemy_controller()->stone_active_value()) {
            auto* extra = player_record(0);
            extra->add_stone_gauge(reward);
        }
        auto kind = static_cast<std::int32_t>(script_random.next() % 5u);
        auto* stone = weapon_stone_info(0);
        auto& position = position_ref();
        stone->record_damage(&position, 2000, kind + 9);
        if (!stone_enemy_controller()->stone_active_value()) {
            if (kind != 4) {
                auto* target = player_record(0);
                auto* selected = player_record(0);
                const auto configuration = selected->starting_configuration(kind);
                target->add_reward(configuration, reward);
            } else {
                kind = static_cast<std::int32_t>(script_random.next() % 8u);
                auto* target = player_record(0);
                target->add_reward(kind, reward);
            }
        }
    }
    if (state.defeat_subroutine != -1) {
        terminate_async();
        reset();
        select_subroutine_index(state.defeat_subroutine);
        SptInf::tick(0.0f);
        state.defeat_subroutine = -1;
        if ((state.flags.state_word >> enemy_state_flag::survives_defeat_subroutine_bit) & 1u) return 0;
    }
    if (callback) {
        auto& invoke = callback;
        invoke(this);
    }
    return 1;
}
