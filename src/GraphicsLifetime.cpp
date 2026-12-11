#include "Graphics.hpp"

namespace th20 {

// Shutdown destroys the two Worker members in reverse declaration order.
// Their destructors own the native thread close/join protocol.
Graphics::~Graphics() = default;

// Native static storage at 0x005C4D40, constructed before window startup
// and registered for destruction at process exit.
Graphics process_graphics;

} // namespace th20
