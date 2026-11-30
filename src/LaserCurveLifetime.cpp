#include "LaserCurveInf.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {

LaserCurveInf::~LaserCurveInf() {
    slot_24();
}

std::int32_t LaserCurveInf::slot_24() {
    LaserCurvePathState* node = path_state.next;
    while (node != nullptr) {
        LaserCurvePathState* next = node->next;
        process_allocator->release_object(node);
        // Retain the native released-cursor reset before advancing.
        node = nullptr;
        node = next;
    }
    path_state.next = nullptr;
    TH20_RELEASE_BYTES_AND_RESET(field_132c);
    TH20_RELEASE_BYTES_AND_RESET(point_data);
    return 0;
}

} // namespace th20
