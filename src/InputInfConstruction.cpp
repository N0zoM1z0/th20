// InputInf construction and destruction.
#include "InputInf.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
// 0x005B8898, set by the constructor.
extern InputInf* process_input_inf;

InputInf::InputInf() noexcept
    : poll_count(0), num_devices(0), last_input_kind(0), direct_input(nullptr),
      devices(), keyboard_input_device(nullptr), pad_devices{nullptr},
      view_devices{}, logical_views{}, bindings()
{
    ecl_diagnostic_hint("initialize InputInf\n");
    process_input_inf = this;
}
// Unregisters the update callback, shuts down the input devices and clears
// the global pointer.
InputInf::~InputInf() {
    ecl_diagnostic_hint("shutdown InputInf\n");
    process_chain->remove(update_node);
    shutdown();
    process_input_inf = nullptr;
}

} // namespace th20
