#include "Bullet.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticLog.hpp"
#include "GameController.hpp"
#include <ranges>
// Keep the SDK range constructors at their native out-of-line boundaries.
using BulletIterator = th20::BulletPool::iterator;
using CountedBulletIterator = std::counted_iterator<BulletIterator>;
template __declspec(noinline) BulletIterator&& std::move<BulletIterator&>(BulletIterator&) noexcept;
template __declspec(noinline) CountedBulletIterator&& std::move<CountedBulletIterator&>(CountedBulletIterator&) noexcept;
template __declspec(noinline) std::default_sentinel_t&& std::move<std::default_sentinel_t&>(std::default_sentinel_t&) noexcept;
namespace th20 {
std::int32_t __cdecl bullet_update_callback(void* owner) {
    if (current_game_controller && current_game_controller->update_suppressed()) return 1;
    ++static_cast<BulletController*>(owner)->age;
    return static_cast<BulletController*>(owner)->rebuild_active_bullets();
}
std::int32_t __cdecl bullet_draw_callback(void* owner) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return 1;
    return static_cast<BulletController*>(owner)->draw_groups();
}
std::int32_t BulletController::initialize(std::int32_t index) {
    if (!(file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(7, "bullet.anm"))) {
        // Original CP932 message: missing or damaged enemy bullet data.
        report_log_message(&diagnostic_log, "\x93\x47\x92\x65\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    session.context(index).set_bullet_controller(this);
    select_context(index);
    current_animation_pool->select_view(view_index);
    next_bullet = pool.data();
    pool[2000].state = 5;
    update_node = register_update_disabled(38, bullet_update_callback, this);
    draw_node = register_draw_disabled(41, bullet_draw_callback, this);
    free.reset(nullptr);
    active.reset(nullptr);
    std::int32_t bullet_index = 0;
    for (auto& bullet : std::ranges::subrange{
             std::counted_iterator{
                 std::ranges::begin(pool),
                 static_cast<int>(pool.size()) < 2000 ? static_cast<int>(pool.size()) : 2000},
             std::default_sentinel}) {
        bullet.index = bullet_index++;
        free.prepend(&bullet.link);
    }
    return 0;
}
}
