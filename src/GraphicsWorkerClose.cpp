// Graphics worker interruption cleanup (0x004D9E30).
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
#include "Worker.hpp"
namespace th20 {
extern const char graphics_worker_close_message[];
void Graphics::bail_out() {
    ecl_diagnostic_hint(graphics_worker_close_message);
    sub_thread.close_and_detach();
    sub_thread.close_and_join();
}
}
