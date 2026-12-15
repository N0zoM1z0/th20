// Whole native 111-byte SprtInf pool draw-staging reset at 0x00445A40.
// The original three frame-recovery callers pass the real process pool.
// Its ~130 MiB layout is not allocated here: fields are addressed on the
// borrowed SprtCtrlInf, with only native-observed offsets modeled.
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {
// Borrowed subclass changes no ABI layout and is never instantiated.

void SprtCtrlInf::reset_staging_buffers() {
 quad_count=0;
 sprtVERTEXC* first=textured_vertices;
 textured_current=first;
 textured_begin=first;
 unread_colored_count=0;
 SpriteColoredVertex* second=colored_vertices;
 colored_current=second;
 colored_begin=second;
}
}
