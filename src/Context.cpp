#include "Context.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "Player.hpp"
namespace th20 {
WeaponStoneInf* Context::weapon_stone_info() {return static_cast<WeaponStoneInf*>(overlay_owner);}
SmallScoreInf* Context::item_reward_popup_queue() {return static_cast<SmallScoreInf*>(reward_popups);}
void Context::set_item_reward_popup_queue(SmallScoreInf* value) {reward_popups=value;}
Player* Context::player() { return static_cast<Player*>(player_task); }
Context::Context() noexcept
    : primary_owner(nullptr), player_task(nullptr), enemies(nullptr), items(nullptr),
      card_owner(nullptr), lasers(nullptr), bombs(nullptr), reward_popups(nullptr),
      effects(nullptr), current_player(nullptr), hits(nullptr), overlay_owner(nullptr) {}
BulletInf* Context::bullet_controller() {return primary_owner;}
LaserInf* Context::laser_controller() { return lasers; }
void Context::set_bullet_controller(BulletInf* value) {primary_owner=value;}
EnemyCtrlInf* Context::enemy_controller() { return enemies; }
PlayerRecord* Context::player_record() { return current_player; }
void Context::set_player_record(PlayerRecord* value) { current_player = value; }
CardInf* Context::card() { return card_owner; }
void Context::set_card(CardInf* value) { card_owner=value; }
HitCtrlInf* Context::hit_controller() { return hits; }
void Context::set_hit_controller(HitCtrlInf* value) { hits=value; }
BombInf* Context::bomb_controller() {return bombs;}
void Context::set_bomb_controller(BombInf* value) {bombs=value;}
void Context::set_laser_controller(LaserInf* value) { lasers = value; }

}
