#include "Bullet.hpp"
#include "EclDiagnostic.hpp"
#include "Session.hpp"
namespace th20 {
BulletExtendedCommands::BulletExtendedCommands() noexcept {}
BulletInf::BulletInf() noexcept
    :next_bullet(nullptr),draw_heads{nullptr},draw_tails{nullptr},bullet_count(0),safe_distance_squared(0),age(0),
     item_counter(0),unread_counter_after_items(0),cancel_counter(0),file(nullptr),
     unread_stage_word_first(0),unread_stage_word_second(0),unread_stage_word_third(0),view_index(0),context(nullptr) {
    ecl_diagnostic_hint("initialize BulletInf\n");
}
void BulletInf::disable() {
    if(update_node) update_node->disable();
    if(draw_node) draw_node->disable();
    auto& bullets=pool;
    auto* iterator=bullets._Unchecked_begin();
    auto* end=bullets._Unchecked_end();
    for(;iterator!=end;++iterator) {
        auto& bullet=*iterator;
        bullet.metadata.reset();
    }
}
void BulletInf::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}
void BulletInf::set_reflection_bounds(float x, float y) {
    reflection_bounds.x = x;
    reflection_bounds.y = y;
}
void BulletInf::set_safe_distance_squared(float value) { safe_distance_squared=value; }
SprtGroupInf* BulletInf::animation_file() const { return file; }
std::int32_t BulletInf::count() {return bullet_count;}
BulletInf* bullet_controller(std::int32_t index) {
    return session.context(index).bullet_controller();
}
}
// Keep the native pool's generated destruction contribution available here.
template std::array<th20::Bullet,2001>::~array();
