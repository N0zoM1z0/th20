#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "DiagnosticAllocator.hpp"
#include "RenderMesh.hpp"

using namespace th20;

namespace th20 {
void __fastcall mark_enemy_for_release(EnemyInf* enemy);

} // namespace th20

using namespace th20;

void EnemyCtrlInf::forget(EnemyInf* enemy) {
    if (iteration_cursor == reinterpret_cast<std::uintptr_t>(&enemy->controller_link)) {
        iteration_cursor = reinterpret_cast<std::uintptr_t>(enemy->controller_link.next_value());
    }
    enemy->controller_link.detach();
    if (((enemy->state.flags.state_word >> enemy_state_flag::excluded_from_enemy_count_bit) & 1) == 0) {
        --enemy_count;
    }
}

namespace th20 {
} // namespace th20

EnemyInf::~EnemyInf() {
    {
        auto& list = children;
        for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
            auto* link = it.get();
            mark_enemy_for_release(link->node_value());
        }
    }
    parent_link.detach();
    context->enemy_controller()->forget(this);
    if (((state.flags.state_word >> enemy_state_flag::excluded_from_enemy_count_bit) & 1) == 0) {
        if ((state.flags.state_word >> enemy_state_flag::boss_bit) & 1) {
            context->enemy_controller()->set_selected(state.boss_index, nullptr);
        }
        for (auto& animation : state.animations) {
            animation.handle.retire();
        }
    }
    process_allocator->release_object(state.mesh);
    state.mesh = nullptr;
}
