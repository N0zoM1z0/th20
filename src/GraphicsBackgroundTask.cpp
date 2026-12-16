#include "Graphics.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

std::int32_t Graphics::start_background_task(void (&task)(void*), void* argument) {
    ecl_diagnostic_hint("StartSubThread\n");
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(6));
    sub_thread.start(task, argument);
    return 0;
}

} // namespace th20
