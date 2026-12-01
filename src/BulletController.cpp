#include "Bullet.hpp"
#include "EclDiagnostic.hpp"
#include "Session.hpp"
namespace th20 {
BulletExtendedCommands::BulletExtendedCommands() noexcept {}
BulletController::BulletController() noexcept
    :next_bullet(nullptr),draw_heads{nullptr},draw_tails{nullptr},bullet_count(0),field_48(0),age(0),
     item_counter(0),field_286d84(0),cancel_counter(0),file(nullptr),
     field_286d90(0),field_286d94(0),field_286d98(0),view_index(0),context(nullptr) {
    ecl_diagnostic_hint("initialize BulletInf\n");
}
void BulletController::disable() {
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
void BulletController::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}
void BulletController::set_vector_4c(float x, float y) {
    vector_4c.x = x;
    vector_4c.y = y;
}
void BulletController::set_scalar_48(float value) { field_48=value; }
AnimationFile* BulletController::animation_file() const { return file; }
std::int32_t BulletController::count() {return bullet_count;}
BulletController* bullet_controller(std::int32_t index) {
    return session.context(index).bullet_controller();
}
}
// Keep the native pool's generated destruction contribution available here.
template std::array<th20::Bullet,2001>::~array();
