#include "LaserCurveInf.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template LaserCurvePathState* DiagnosticAllocator::allocate_object<LaserCurvePathState>(const char*);

LaserCurvePathState* LaserCurveInf::append_path_node(float time) {
    LaserCurvePathState* tail = &path_state;
    while (tail->next != nullptr)
        tail = tail->next;

    LaserCurvePathState* node = process_allocator->allocate_object<LaserCurvePathState>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.h:468 CurveEquationInf");
    if (node != nullptr) {
        tail->field_0c = time;
        node->field_08 = time;
        node->next = nullptr;
        node->previous = tail;
    }
    tail->next = node;
    return tail->next;
}

} // namespace th20
