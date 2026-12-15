#include "LaserCurveInf.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template CurveEquationInf* DiagnosticAllocator::allocate_object<CurveEquationInf>(const char*);

CurveEquationInf* LaserCurveInf::append_path_node(float time) {
    CurveEquationInf* tail = &path_state;
    while (tail->next != nullptr)
        tail = tail->next;

    CurveEquationInf* node = process_allocator->allocate_object<CurveEquationInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.h:468 CurveEquationInf");
    if (node != nullptr) {
        tail->end_time = time;
        node->start_time = time;
        node->next = nullptr;
        node->previous = tail;
    }
    tail->next = node;
    return tail->next;
}

} // namespace th20
