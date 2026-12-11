// Native renderer owner teardown. The actual owning storage is shared with
// the complete constructor, including the pool and both resident Animations.
#include "AnimationRendererStorage.hpp"
#include "NativeSpawnAnimationPoolView.hpp"

namespace th20 {

void __fastcall retire_all_renderer_44a3a0(NativeSpawnRendererView* renderer);

AnimationRendererStorage::~AnimationRendererStorage() noexcept {
    retire_all_renderer_44a3a0(reinterpret_cast<NativeSpawnRendererView*>(
        reinterpret_cast<NativeRendererPoolSelector*>(&renderers)->renderer_index_449490(0)));
}

} // namespace th20
