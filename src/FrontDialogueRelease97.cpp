#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {
template void DiagnosticAllocator::release_object<Dialogue>(Dialogue*);
}
