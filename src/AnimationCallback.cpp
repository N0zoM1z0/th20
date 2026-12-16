#include "AnimationCallback.hpp"
#include "Animation.hpp"
#include "Bullet.hpp"
#include "BulletStyle.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
SprtFuncBaseInf::SprtFuncBaseInf(SprtInf* receiver) : animation(nullptr) {
    animation = receiver;
    receiver->set_callback(this);
}
SprtFuncBaseInf::~SprtFuncBaseInf() = default;
std::int32_t SprtFuncBaseInf::update() { return 0; }
std::int32_t SprtFuncBaseInf::draw() { return 0; }
std::int32_t SprtFuncBaseInf::on_release() { return 0; }
std::int32_t SprtFuncBaseInf::interrupt(std::int32_t) { return 0; }
std::int32_t SprtFuncBaseInf::unused_callback(std::int32_t) { return 0; }
SprtFuncBaseInf* SprtInf::set_callback(SprtFuncBaseInf* value) {
    callback = value;
    return value;
}
void SprtInf::interrupt(std::int32_t event) {
    if (callback) callback->interrupt(event);
    base.pending_interrupt = event;
}
std::int32_t Bullet::type() const { return bullet_type; }
std::int32_t Bullet::color_index() const { return bullet_color_index; }
std::int32_t bullet_animation_script(SprtInf* animation, std::int32_t script) {
    Bullet* bullet = static_cast<Bullet*>(animation->user_data);
    if (static_cast<std::int32_t>(bullet_styles[bullet->type()].colors[0].words[BulletColorStyle::first_remap_index]) >= 0)
        return static_cast<std::int32_t>(bullet_styles[bullet->type()].colors[bullet->color_index()].words[script]);
    else
        return script;
}
template void DiagnosticAllocator::release_object<SprtFuncBaseInf>(SprtFuncBaseInf*);
}
