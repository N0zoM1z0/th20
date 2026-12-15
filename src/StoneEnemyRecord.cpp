#include "StoneEnemyRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "DiagnosticObjectFactories.hpp"

using namespace th20;

StoneEnemyInf::StoneEnemyInf()
    : link(), enemy_handle(), marker_animation(), effect_timer() {
    // The original constructor first default-constructs the five-pointer link,
    // then publishes this record as its node. Keep the separate initialize call.
    link.initialize(this);
}

namespace th20 {

// The native source diagnostic string is the exact original __FILE__/line/type
// label passed to DiagnosticAllocator::allocate_object from game/stoneenemy.cpp.
const char stone_enemy_record_diagnostic_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\stoneenemy.cpp:76 StoneEnemyInf";

template StoneEnemyRecord* DiagnosticAllocator::allocate_object<StoneEnemyRecord>(const char*);

// Native 0x00512F60: allocate the record, append its intrusive link, then run
// the native record/UI initializer. The EnemyInf dispatcher passes the raw handle
// word; the native body forwards those same four bytes as the EnemyID value
// argument without constructing a new identifier.
void StoneEnemyCtrlInf::add_record(std::int32_t enemy_handle, std::int32_t color) {
    auto* const record = process_allocator->allocate_object<StoneEnemyRecord>(
        stone_enemy_record_diagnostic_label);
    records.append(&record->link);
    record->Start(reinterpret_cast<const EnemyID&>(enemy_handle), color);
}

} // namespace th20
