#include "Bullet.hpp"
#include "NativeFileClearPoolView.hpp"
#include <cstring>
#include <ranges>
using BulletIterator = th20::BulletPool::iterator;
using CountedBulletIterator = std::counted_iterator<BulletIterator>;
// Preserve the native out-of-line move/forward boundaries in the SDK range
// constructors and fill path; each forwards through the shared 8-byte head.
template __declspec(noinline) BulletIterator&& std::move<BulletIterator&>(BulletIterator&) noexcept;
template __declspec(noinline) CountedBulletIterator&& std::move<CountedBulletIterator&>(CountedBulletIterator&) noexcept;
template __declspec(noinline) std::default_sentinel_t&& std::move<std::default_sentinel_t&>(std::default_sentinel_t&) noexcept;
template __declspec(noinline) th20::AnimationHandle*& std::forward<th20::AnimationHandle*&>(th20::AnimationHandle*&) noexcept;
namespace th20 {
void BulletController::reset_for_stage() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(7, 0);
    std::memset(pool.data(), 0, sizeof(pool));
    next_bullet = pool.data();
    pool[2000].state = 5;
    handles.fill(AnimationHandle(0));
    free.reset(nullptr);
    std::int32_t index = 0;
    for (auto& bullet : std::ranges::subrange{
             std::counted_iterator{
                 std::ranges::begin(pool),
                 static_cast<int>(pool.size()) < 2000 ? static_cast<int>(pool.size()) : 2000},
             std::default_sentinel}) {
        bullet.link.initialize(&bullet);
        bullet.index = index++;
        free.prepend(&bullet.link);
    }
    active.reset(nullptr);
    set_vector_4c(0.0f, 0.0f);
    item_counter = 0;
    field_286d90 = 0;
    field_286d94 = 0;
    field_286d98 = 0;
}
}
