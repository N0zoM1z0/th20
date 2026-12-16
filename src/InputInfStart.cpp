#include "InputInf.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
namespace th20 {
extern InputButtonState* process_input_views[4];
extern InputButtonState process_button_states[4];
// InputInf startup. The three 16-byte binding records are assigned one by
// one; the game copies them separately rather than as one 48-byte block.
std::int32_t InputInf::start() {
    ecl_diagnostic_hint("start InputInf\n");
    poll_count = 0;
    for (std::int32_t i = 0; i < 2; ++i) {
        bindings[i].pad = process_graphics.configuration.bindings[i].pad;
        bindings[i].alternate_pad = process_graphics.configuration.bindings[i].alternate_pad;
        bindings[i].keyboard = process_graphics.configuration.bindings[i].keyboard;
    }
    initialize_devices();
    for (std::int32_t i = 0; i < 4; ++i)
        process_input_views[i] = &process_button_states[i];
    return 0;
}
}
