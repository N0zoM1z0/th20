#include "EnemyController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "DiagnosticAllocator.hpp"

using namespace th20;

EnemyID::EnemyID(std::uint32_t input) noexcept : value(input) {}

namespace th20 {

void EnemyController::retire_for_transition() {
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(animation_files.size()); ++index) {
        static_cast<NativeFileClearPoolView*>(current_animation_pool)
            ->retire_file_animations(index + 25, 0);
    }
    {
        auto& list = enemies;
        for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
            auto* link = it.get();
            auto* enemy = link->node_value();
            process_allocator->release_object(enemy);
        }
    }
    data.handles.fill(EnemyHandle(0));
    loaded_names.clear();
    disable_callbacks();
    field_cc = 0;
    data.field_34 = 0;
    data.field_30 = 0;
    data.counters.reset();
}

} // namespace th20
