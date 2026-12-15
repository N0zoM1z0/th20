#include "DiagnosticAllocator.hpp"
#include "RenderMesh.hpp"

namespace th20 {
// Stage script reset destroys the current mesh and frees its storage under
// the same allocator lock as the other referenced resource owners.
template void DiagnosticAllocator::release_referenced_object<RenderMeshInf>(
    RenderMeshInf* const&);
} // namespace th20
