#include "DialogueText.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template MsgInf* DiagnosticAllocator::allocate_object<MsgInf,std::uint8_t*>(const char*,std::uint8_t*);
}
