#include "StoneEnemyRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

StoneEnemyController* process_stone_enemies = nullptr;

void create_task_514240() {
    process_stone_enemies = process_allocator->allocate_object<StoneEnemyController>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\stoneenemy.cpp:67 StoneEnemyCtrlInf");
}


StoneEnemyController::StoneEnemyController() = default;

StoneEnemyController::~StoneEnemyController() {
    auto& list = records;
    for (auto it = list.begin(), *finish = list.end(); it.differs(finish); it.advance()) {
        auto* link = it.get();
        auto* record = link->node_value();
        process_allocator->release_object(record);
    }
}

void destroy_stone_enemy_controller() {
    process_allocator->release_object(process_stone_enemies);
    process_stone_enemies = nullptr;
}

} // namespace th20
