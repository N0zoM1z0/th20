#include "SystemProtocol.hpp"
#include "Bomb.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
BombBaseInf::BombBaseInf():unread_word_after_vtable(0),unread_word_after_animations(0),unread_word_before_interpolation(0),view_index(0),context(nullptr) {}
BombBaseInf::~BombBaseInf() {
    never_spawned_animation.retire();bomb_animation.retire();
    bomb_controller(0)->active_bomb=nullptr;
    bomb_controller(0)->active_state=0;
}
void BombBaseInf::select_context(std::int32_t index) {
    view_index=index;context=&session.context(view_index);
}
std::int32_t BombBaseInf::update() {return 0;}
std::int32_t BombBaseInf::draw() {return 0;}
std::int32_t BombBaseInf::finish() {return 0;}
std::int32_t BombBaseInf::event(const FVector*,const Vector2*) {return 0;}
BombInf::BombInf() noexcept
    :unread_word_after_task(0),active_bomb(nullptr),active_state(0),unread_word_after_age(0),unread_word_before_view_index(0),
     view_index(0),context(nullptr) {
    ecl_diagnostic_hint("initialize BombInf \n");
}
BombInf::~BombInf() {
    ecl_diagnostic_hint("shutdown BombInf \n");
    process_allocator->release_object(active_bomb);active_bomb=nullptr;
    process_chain->remove(update_node);process_chain->remove(draw_node);
}
void BombInf::select_context(std::int32_t index) {
    view_index=index;context=&session.context(view_index);
}
std::int32_t BombInf::initialize(std::int32_t index) {
    update_node=register_update(update_priority::bomb,update_callback,this);
    draw_node=register_draw(draw_priority::bomb,draw_callback,this);
    age=0;active_bomb=nullptr;select_context(index);return 0;
}
std::int32_t BombInf::draw() {
    if (active_bomb) active_bomb->draw();
    return chain_action::continue_chain;
}
std::int32_t BombInf::event(const FVector* position,const Vector2* dimensions) {
    if (active_bomb) active_bomb->event(position,dimensions);
    return 0;
}
std::int32_t BombInf::finish() {return active_bomb?active_bomb->finish():0;}
std::int32_t BombInf::update_callback(void* owner) {
    return static_cast<BombInf*>(owner)->update();
}
std::int32_t BombInf::draw_callback(void* owner) {
    return static_cast<BombInf*>(owner)->draw();
}
BombInf* bomb_controller(std::int32_t index) {return session.context(index).bomb_controller();}
}
