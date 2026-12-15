// Original 187-byte ScreenInf constructor at 0x004233B0.
#include "NativeScreenEffect.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
using namespace th20;

ScreenInf::ScreenInf() noexcept
    : TaskInf(), effect_mode(0), unread_word(0), alpha(0),
      param1(0), param2(0), param3(0), param4(0), release_requested(0),
      timer(), point_index(0) {
    ecl_diagnostic_hint("initialize ScreenInf\n");
}
ScreenInf::~ScreenInf() {
    ecl_diagnostic_hint("shutdown ScreenInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
}
