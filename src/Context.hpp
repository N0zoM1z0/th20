#pragma once
#include "TaskInfo.hpp"
class PlayerInf;
class EnemyCtrlInf;
class EffectInf;
namespace th20 {
using Player = ::PlayerInf;
class ItemInf;
class BulletInf;
struct PlayerRecord;
class CardInf;
class HitCtrlInf;
class BombInf;
class WeaponStoneInf;
class LaserInf;
class SmallScoreInf;
// Twelve independent context slots. Unresolved pointer roles retain offsets.
struct Context {
    BulletInf* primary_owner;
    void* object_04;
    EnemyCtrlInf* enemies;
    ItemInf* object_0c;
    CardInf* card_owner;
    LaserInf* object_14;
    BombInf* object_18;
    void* object_1c;
    EffectInf* object_20;
    PlayerRecord* current_player;
    HitCtrlInf* hits;
    TaskInf* overlay_owner;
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
    EffectInf* effect_info();
    void set_effect_info(EffectInf* value);
    WeaponStoneInf* weapon_stone_info();
    void set_weapon_stone_info(WeaponStoneInf* owner);
    SmallScoreInf* item_reward_popup_queue();
    void set_item_reward_popup_queue(SmallScoreInf* value);
    BulletInf* bullet_controller();
    LaserInf* laser_controller();
    void set_laser_controller(LaserInf* value);
    void set_bullet_controller(BulletInf* value);
    EnemyCtrlInf* enemy_controller();
    void set_enemy_controller(EnemyCtrlInf* owner);
    PlayerRecord* player_record();
    void set_player_record(PlayerRecord* value);
    CardInf* card();
    void set_card(CardInf* value);
    BombInf* bomb_controller();
    void set_bomb_controller(BombInf* value);
    void release_bomb_controller();
    HitCtrlInf* hit_controller();
    void set_hit_controller(HitCtrlInf* value);
};
#if defined(_M_IX86)
static_assert(sizeof(Context)==0x30);
#endif
}
