// Native renderer owner teardown. The actual owning storage is shared with
// the complete constructor, including the pool and both resident Animations.
#include "AnimationRendererStorage.hpp"

namespace th20 {

void __fastcall retire_all_renderer_44a3a0(RendererGroup* renderer);

AnimationRendererStorage::~AnimationRendererStorage() noexcept {
    retire_all_renderer_44a3a0(&renderers[0]);
}

} // namespace th20
