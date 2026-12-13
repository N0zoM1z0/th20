// Complete original 347B RendererPool classification, two real 382B/394B
// whole-exact classification calls, 806B dispatch and 230B staging follow-up.
// The separate 806B classification-action and 230B staging callees are
// both now WHOLE STRICT EXACT; original code heads remain independent.
#include "AnimationRuntimeOwner.hpp"
#include "NativeSpawnAnimationPoolView.hpp"
#include "AnimationRendererStorage.hpp"
#include "LockRegistry.hpp"
#include <mutex>
#include <cstdint>
namespace th20 {
int AnimationRendererStorage::select_renderer_group_449e40(int identifier) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    for(int view=0;view<1;++view) {
        auto* first=&renderers[view];
        int count=first->classify_primary_44a090(identifier);
        if(count!=0) {
            select_draw_layer(identifier,view);
            apply_renderer_staging_449fa0(&renderers[view]);
        }
        auto* second=&renderers[view];
        count=second->classify_secondary_44a210(identifier);
        if(count!=0) {
            select_draw_layer(identifier,view);
            apply_renderer_staging_449fa0(&renderers[view]);
        }
    }
    return 1;
}
}
