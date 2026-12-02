#include "PlayerStorage.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template PlayerShot* DiagnosticAllocator::allocate_object<PlayerShot>(const char*);
}
