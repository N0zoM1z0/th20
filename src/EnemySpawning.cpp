#include "GameplayProtocol.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template EnemyInf* DiagnosticAllocator::allocate_object<EnemyInf>(const char*);

} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::count() const { return static_cast<std::int32_t>(enemy_count); }

std::int32_t EnemyCtrlInf::capacity() const { return static_cast<std::int32_t>(data.spawn_limit); }

EnemyInf* EnemyCtrlInf::create(const char* name, const EnemySpawn& parameters, EnemyInf* parent) {
    EnemyInf* enemy = process_allocator->allocate_object<EnemyInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\enemy.cpp:69 EnemyInf");
    enemy->initialize(player_index, name);
    if (parent) {
        auto& children = parent->children;
        children.append(&enemy->parent_link);
    }
    enemy->apply_spawn(parameters);
    auto& list = enemies;
    list.prepend(&enemy->controller_link);
    ++enemy_count;
    return enemy;
}

void EnemyCtrlInf::clear() {
    auto& list = enemies;
    for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
        auto* link = it.get();
        auto* enemy = link->node_value();
        if (!(((enemy->state.flags.script_word >> enemy_script_flag::intangible_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::immortal_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::exempt_from_clear_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::boss_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::clear_exempt_bit) & 1u))
            || ((enemy->state.flags.script_word >> enemy_script_flag::always_cleared_bit) & 1u)) {
            enemy->state.pattern.reset();
            enemy->state.damage_source.x = 0;
            enemy->state.damage_source.y = 192.0f;
            enemy->state.section_credit = 0;
            enemy->defeat();
            for (auto& animation : enemy->state.animations) animation.handle.retire();
            enemy->state.animations.clear();
            enemy->state.flags.state_word |= enemy_state_flag::marked_for_release;
        }
    }
    data.unread_update_clock++;
}

void EnemyCtrlInf::clear_matching(std::int32_t group) {
    auto& list = enemies;
    for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
        auto* link = it.get();
        auto* enemy = link->node_value();
        if (!(((enemy->state.flags.script_word >> enemy_script_flag::intangible_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::immortal_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::exempt_from_clear_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::boss_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::clear_exempt_bit) & 1u))
            || ((enemy->state.flags.script_word >> enemy_script_flag::always_cleared_bit) & 1u)) {
            if (enemy->state.clear_group == group) {
                enemy->state.pattern.reset();
                enemy->state.damage_source.x = 0;
                enemy->state.damage_source.y = 192.0f;
                enemy->state.section_credit = 0;
                enemy->defeat();
                for (auto& animation : enemy->state.animations) animation.handle.retire();
                enemy->state.animations.clear();
                enemy->state.flags.state_word |= enemy_state_flag::marked_for_release;
            }
        }
    }
    data.unread_update_clock++;
}

void EnemyCtrlInf::clear_without_defeat_scripts() {
    auto& list = enemies;
    for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
        auto* link = it.get();
        auto* enemy = link->node_value();
        if (!(((enemy->state.flags.script_word >> enemy_script_flag::intangible_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::immortal_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::exempt_from_clear_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::boss_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::clear_exempt_bit) & 1u))
            || ((enemy->state.flags.script_word >> enemy_script_flag::always_cleared_bit) & 1u)) {
            enemy->state.pattern.reset();
            enemy->state.damage_source.x = 0;
            enemy->state.damage_source.y = 192.0f;
            enemy->state.section_credit = 0;
            enemy->state.defeat_subroutine = -1;
            enemy->defeat();
            for (auto& animation : enemy->state.animations) animation.handle.retire();
            enemy->state.animations.clear();
            enemy->state.flags.state_word |= enemy_state_flag::marked_for_release;
        }
    }
    data.unread_update_clock++;
}

void EnemyCtrlInf::clear_non_stone() {
    auto& list = enemies;
    for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
        auto* link = it.get();
        auto* enemy = link->node_value();
        if (!(((enemy->state.flags.script_word >> enemy_script_flag::intangible_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::immortal_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::exempt_from_clear_bit) & 1u)
            || ((enemy->state.flags.state_word >> enemy_state_flag::boss_bit) & 1u)
            || ((enemy->state.flags.script_word >> enemy_script_flag::clear_exempt_bit) & 1u))
            || ((enemy->state.flags.script_word >> enemy_script_flag::always_cleared_bit) & 1u)) {
            if (!enemy->state.is_stone_enemy()) {
                enemy->state.pattern.reset();
                enemy->state.damage_source.x = 0;
                enemy->state.damage_source.y = 192.0f;
                enemy->state.section_credit = 0;
                enemy->defeat();
                for (auto& animation : enemy->state.animations) animation.handle.retire();
                enemy->state.animations.clear();
                enemy->state.flags.state_word |= enemy_state_flag::marked_for_release;
            }
        }
    }
    data.unread_update_clock++;
}

void EnemyCtrlInf::set_last_defeat_direction(float angle) { last_defeat_direction = angle; }
