#include "SystemProtocol.hpp"
#include "EnemyController.hpp"
#include "EclFileLoader.hpp"
#include "Context.hpp"
#include "Session.hpp"
#include "SprtCtrlInf.hpp"
#include "FunctionChainController.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "GameController.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {

void Context::set_enemy_controller(EnemyCtrlInf* owner) { enemies = owner; }

} // namespace th20

using namespace th20;

void EnemyCtrlInf::bind_player(std::int32_t index) {
    player_index = index;
    context = &session.context(player_index);
}

std::int32_t EnemyCtrlInf::reset_for_stage(const char* filename) {
    data.unread_update_clock = 0;
    enemies.reset(nullptr);
    // The original clears its local filename parameter, not the caller's pointer.
    filename = nullptr;
    return 0;
}

std::int32_t EnemyCtrlInf::draw() {
    current_animation_pool->select_draw_layer(6, player_index);
    stone_enemy_controller()->draw_announcement();
    return chain_action::continue_chain;
}

namespace th20 {

std::int32_t __cdecl enemy_controller_draw_callback(void* owner) {
    return static_cast<EnemyCtrlInf*>(owner)->draw();
}

std::int32_t __cdecl enemy_controller_update_callback(void* owner) {
    if (!current_game_controller) return chain_action::continue_chain;
    if (current_game_controller->update_suppressed()) return chain_action::continue_chain;
    if ((current_game_controller->game_flags.bits >> game_flag::object_updates_frozen_bit) & 1u) return chain_action::continue_chain;
    if (current_game_controller->animation_frozen()) return chain_action::continue_chain;
    if (current_game_controller->stage_finish_requested()) return chain_action::continue_chain;
    if (current_game_controller->combat_frozen()) return chain_action::continue_chain;
    return static_cast<EnemyCtrlInf*>(owner)->update();
}

} // namespace th20

using namespace th20;

std::int32_t EnemyCtrlInf::initialize(std::int32_t index, const char* filename) {
    session.context(index).set_enemy_controller(this);
    bind_player(index);
    loader = process_allocator->allocate_object<EclResourceInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\enemy.cpp:205 EclResourceInf");
    { static_cast<EclResourceInf*>(loader)->bind_player(index); }
    loader->load(filename);
    update_node = register_update_disabled(update_priority::enemy_controller, enemy_controller_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::enemy_controller, enemy_controller_draw_callback, this);
    data.unread_update_clock = 0;
    data.spawn_limit = 99999;
    nonboss_collision_disabled = 0;
    return 0;
}

namespace th20 {

EnemyCtrlInf* create_enemy_controller(std::int32_t index, const char* filename) {
    auto* task = process_allocator->allocate_object<EnemyCtrlInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\enemy.cpp:420 EnemyCtrlInf");
    if (!task) return nullptr;
    if (task->initialize(index, filename) != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(task);
        task = nullptr;
    }
    return nullptr;
}

} // namespace th20
