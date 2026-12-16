#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Bullet.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticLog.hpp"
#include "GameController.hpp"
#include <ranges>
// The pool's range constructors are called out of line.
using BulletIterator = th20::BulletPool::iterator;
using CountedBulletIterator = std::counted_iterator<BulletIterator>;
template __declspec(noinline) BulletIterator&& std::move<BulletIterator&>(BulletIterator&) noexcept;
template __declspec(noinline) CountedBulletIterator&& std::move<CountedBulletIterator&>(CountedBulletIterator&) noexcept;
template __declspec(noinline) std::default_sentinel_t&& std::move<std::default_sentinel_t&>(std::default_sentinel_t&) noexcept;
namespace th20 {
std::int32_t __cdecl bullet_update_callback(void* owner) {
    if (current_game_controller && current_game_controller->update_suppressed()) return chain_action::continue_chain;
    ++static_cast<BulletInf*>(owner)->age;
    return static_cast<BulletInf*>(owner)->rebuild_active_bullets();
}
std::int32_t __cdecl bullet_draw_callback(void* owner) {
    if (current_game_controller && current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<BulletInf*>(owner)->draw_groups();
}
std::int32_t BulletInf::initialize(std::int32_t index) {
    if (!(file = current_animation_pool->find_or_load_file(7, "bullet.anm"))) {
        // CP932 message: enemy bullet data is missing or damaged.
        report_log_message(&diagnostic_log, "\x93\x47\x92\x65\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    session.context(index).set_bullet_controller(this);
    select_context(index);
    current_animation_pool->select_view(view_index);
    next_bullet = pool.data();
    pool[2000].state = bullet_state::pool_end;
    update_node = register_update_disabled(update_priority::bullet, bullet_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::bullet, bullet_draw_callback, this);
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
