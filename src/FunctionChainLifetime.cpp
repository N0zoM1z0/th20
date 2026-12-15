#include "FunctionChainController.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Graphics.hpp"

namespace th20 {

FuncCtrlInf* process_chain = nullptr;

FuncCtrlInf::~FuncCtrlInf() {
    shutdown();
}

void FuncCtrlInf::shutdown() {
    process_graphics.bail_out_4d9e30();
    shutting_down = 1;
    update();
    {
        auto& list = update_chain;
        auto iterator = list.begin();
        auto* end = list.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            remove(link->node_value());
        }
    }
    {
        auto& list = draw_chain;
        auto iterator = list.begin();
        auto* end = list.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            remove(link->node_value());
        }
    }
}

template FuncCtrlInf* DiagnosticAllocator::allocate_object<FuncCtrlInf>(const char*);
template void DiagnosticAllocator::release_object<FuncCtrlInf>(FuncCtrlInf*);

} // namespace th20
