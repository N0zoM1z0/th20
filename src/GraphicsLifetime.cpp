#include "Graphics.hpp"

namespace th20 {

// Destroys the two workers in reverse declaration order; their destructors
// close and join the threads.
Graphics::~Graphics() = default;

// 0x005C4D40. Constructed before window startup, destroyed at process exit.
Graphics process_graphics;

} // namespace th20
