// Entire original game Renderer screenshot-frame pending transfer loop
// at 0x0041BFC0, 88B/28-i386. The 439B D3D9 transfer is already a
// separate whole-exact game method on the actual borrowed Renderer owner.
#include "SprtCtrlInf.hpp"
namespace th20 {
void SprtCtrlInf::prepare_frame_41bfc0() {
    for (int index=0; index<4; ++index) {
        if (capture_requests[index].file_index>=0) {
            this->blit_surface_rect_44bb10(&capture_requests[index]);
            capture_requests[index].file_index=-1;
        }
    }
}
}
