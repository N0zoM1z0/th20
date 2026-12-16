// Original 187-byte ScreenInf constructor at 0x004233B0.
#include "ScreenInf.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
using namespace th20;

ScreenInf::ScreenInf() noexcept
    : TaskInf(), effect_mode(0), unread_word(0), alpha(0),
      duration(0), color(0), flash_color(0), envelope_fall(0), release_requested(0),
      timer(), point_index(0) {
    ecl_diagnostic_hint("initialize ScreenInf\n");
}
ScreenInf::~ScreenInf() {
    ecl_diagnostic_hint("shutdown ScreenInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
}
