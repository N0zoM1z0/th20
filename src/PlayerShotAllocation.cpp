#include "PlayerStorage.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template ShotInf* DiagnosticAllocator::allocate_object<ShotInf>(const char*);
}
