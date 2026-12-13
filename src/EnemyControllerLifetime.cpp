#include "EnemyController.hpp"
#include "EclFileLoader.hpp"
#include "EclDiagnostic.hpp"
#include "DiagnosticAllocator.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"

using namespace th20;

EnemyCtrlInf::~EnemyCtrlInf() {
    ecl_diagnostic_hint("shutdown EnemyCtrlInf\n");
    retire_for_transition();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    for (auto record : process_ecl_cache) {
        TH20_RELEASE_BYTES_AND_RESET(record.first);
    }
    process_ecl_cache.clear();
    process_allocator->release_object(loader);
    loader = nullptr;
    loader = nullptr;
    for (std::uint32_t index = 0; index < 8; ++index) {
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(index + 25);
    }
}
