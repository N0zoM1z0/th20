// Original full 82B geometry storage release and 90B pool-record bounds,
// plus native 23B STL index for 0x600-byte PooledAnimation records.
#include "NativeAnimationPoolReleaseViews.hpp"
#include "AnimationRendererStorage.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
void NativeAnimationGeometryReleaseView::release_geometry_44c5f0() {
    if (geometry != nullptr) {
        if (geometry != nullptr) {
            process_allocator->release_bytes(geometry);
            geometry=nullptr;
        }
        geometry_bytes=0;
    }
}
int NativeAnimationPoolRecordView::belongs_to_pool_44d970(Animation* animation) {
    return animation >= &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->pool[0].animation &&
           animation <= &static_cast<AnimationRendererStorage*>(static_cast<AnimationPoolOwner*>(this))->pool[65535].animation;
}

}
