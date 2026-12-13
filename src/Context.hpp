#pragma once
#include "TaskInfo.hpp"
class PlayerInf;
class EnemyCtrlInf;
class EffectInf;
namespace th20 {
using Player = ::PlayerInf;
using EffectInfo = ::EffectInf;
class ItemInf;
using EnemyController = ::EnemyCtrlInf;
class BulletController;
struct PlayerRecord;
class Card;
class HitCtrlInf;
class BombController;
class WeaponStoneInfo;
class LaserController;
class ItemRewardPopupQueue;
// Twelve independent context slots. Unresolved pointer roles retain offsets.
struct Context {
    BulletController* primary_owner;
    void* object_04;
    EnemyController* enemies;
    ItemInf* object_0c;
    Card* card_owner;
    LaserController* object_14;
    BombController* object_18;
    void* object_1c;
    EffectInfo* object_20;
    PlayerRecord* current_player;
    HitCtrlInf* hits;
    TaskInfo* overlay_owner;
    Context() noexcept;
    void release_bullet_controller();
    void release_card();
    void release_effects();
    void release_enemy_controller();
    void release_hit_controller();
    void release_item_controller();
    void release_laser_controller();
    void release_player();
    void release_reward_popup_queue();
    void release_weapon_stone_info();

    ItemInf* item_controller();
    void set_item_controller(ItemInf* owner);
    Player* player();
    void set_player(Player* owner);
    EffectInfo* effect_info();
    void set_effect_info(EffectInfo* value);
    WeaponStoneInfo* weapon_stone_info();
    void set_weapon_stone_info(WeaponStoneInfo* owner);
    ItemRewardPopupQueue* item_reward_popup_queue();
    void set_item_reward_popup_queue(ItemRewardPopupQueue* value);
    BulletController* bullet_controller();
    LaserController* laser_controller();
    void set_laser_controller(LaserController* value);
    void set_bullet_controller(BulletController* value);
    EnemyController* enemy_controller();
    void set_enemy_controller(EnemyController* owner);
    PlayerRecord* player_record();
    void set_player_record(PlayerRecord* value);
    Card* card();
    void set_card(Card* value);
    BombController* bomb_controller();
    void set_bomb_controller(BombController* value);
    void release_bomb_controller();
    HitCtrlInf* hit_controller();
    void set_hit_controller(HitCtrlInf* value);
};
#if defined(_M_IX86)
static_assert(sizeof(Context)==0x30);
#endif
}
