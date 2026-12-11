#include "AnimationRendererStorage.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template AnimationRendererStorage* DiagnosticAllocator::allocate_object<AnimationRendererStorage>(const char*);
template void DiagnosticAllocator::release_object<AnimationRendererStorage>(AnimationRendererStorage*);

} // namespace th20
