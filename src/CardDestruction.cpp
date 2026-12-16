#include "Card.hpp"
#include "FunctionChainController.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
CardInf::~CardInf() {
    info_handles[0].retire();
    info_handles[1].retire();
    info_handles[2].retire();
    ecl_diagnostic_hint("shutdown CardInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
}
}
