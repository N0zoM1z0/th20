#include "Bullet.hpp"
namespace th20 {
BulletColor::BulletColor():value(0) {}
std::uint32_t BulletColor::operator=(std::uint32_t input) { value = input; return input; }
std::uint32_t BulletColor::get() const { return value; }
Bullet::Bullet()
    :link(this),flags{},collision_cooldown(0),animation(nullptr),speed(0),initial_speed(0),
     index(0),script_parameter(0),command_index(0),cancel_script(0),extended_command_index(0),command_loop_remaining(0),
     sound_effect_index(0),draw_group(0),scale(0),bullet_type(0),bullet_color_index(0),state(0),unread_word_after_state(0),
     style(nullptr),draw_next(nullptr),angle(0.0f),command_flags{},graze_interval(0),
     graze_charges(0),unread_word_after_timers(0),view_index(0),context(nullptr) {}
Bullet::~Bullet() = default;
FVector& Bullet::position_ref() { return position; }
SprtInf* Bullet::animation_ref() { return animation; }
void Bullet::set_collision_cooldown_to_ten() { collision_cooldown = 10; }
void Bullet::clear_collision_cooldown() { collision_cooldown = 0; }
}
