// SprtInf allocation factory (0x00447800): one 0x5E4-byte allocation that
// /sdl zero-initializes before the SprtInf constructor runs. The non-/sdl
// pool allocator declares it extern template so only one definition exists.
#include "Animation.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
template SprtInf* DiagnosticAllocator::allocate_object<SprtInf>(const char*);
}
