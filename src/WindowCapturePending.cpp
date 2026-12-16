// Performs the surface copies queued by the window frame (0x0041BFC0).
#include "SprtCtrlInf.hpp"
namespace th20 {
void SprtCtrlInf::prepare_frame() {
    for (int index=0; index<4; ++index) {
        if (capture_requests[index].file_index>=0) {
            this->blit_surface_rect(&capture_requests[index]);
            capture_requests[index].file_index=-1;
        }
    }
}
}
