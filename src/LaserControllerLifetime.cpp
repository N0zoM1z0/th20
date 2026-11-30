#include "LaserParameters.hpp"
#include "FunctionChainController.hpp"
#include "DiagnosticAllocator.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

void LaserController::destroy_lasers() {
    {
        auto& list = active;
        auto it = list.begin();
        auto* last = list.end();
        for (; it.differs(last); it.advance()) {
            auto* link = it.get();
            link->node_value()->link.detach();
            process_allocator->release_object(link->node_value());
        }
    }
    count = 0;
}

LaserController::~LaserController() {
    ecl_diagnostic_hint("shutdown LaserInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    destroy_lasers();
}

} // namespace th20
