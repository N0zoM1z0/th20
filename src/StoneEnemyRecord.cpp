#include "StoneEnemyRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "DiagnosticObjectFactories.hpp"

using namespace th20;

StoneEnemyInf::StoneEnemyInf()
    : link(), enemy_handle(), marker_animation(), effect_timer() {
    // Construct the link, then make this record its node.
    link.initialize(this);
}

namespace th20 {

// Allocation label passed to DiagnosticAllocator::allocate_object.
const char stone_enemy_record_diagnostic_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\stoneenemy.cpp:76 StoneEnemyInf";

template StoneEnemyRecord* DiagnosticAllocator::allocate_object<StoneEnemyRecord>(const char*);

// Allocates a record, appends its link and runs the record/UI initializer
// (0x00512F60). The enemy handle word is forwarded unchanged as the EnemyID.
void StoneEnemyCtrlInf::add_record(std::int32_t enemy_handle, std::int32_t color) {
    auto* const record = process_allocator->allocate_object<StoneEnemyRecord>(
        stone_enemy_record_diagnostic_label);
    records.append(&record->link);
    record->Start(reinterpret_cast<const EnemyID&>(enemy_handle), color);
}

} // namespace th20
