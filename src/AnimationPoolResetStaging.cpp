// Pool draw-staging reset (0x00445A40), called by the three frame-recovery
// paths. Only the staging fields of SprtCtrlInf are touched.
#include "SprtCtrlInf.hpp"
#include <cstdint>
namespace th20 {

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
