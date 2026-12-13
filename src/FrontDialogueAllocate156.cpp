#include "DialogueText.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template Dialogue* DiagnosticAllocator::allocate_object<Dialogue,std::uint8_t*>(const char*,std::uint8_t*);
}
