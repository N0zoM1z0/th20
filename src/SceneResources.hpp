#pragma once

class StoneMenuInf;

class EffectInf;
namespace th20 {

class WeaponStoneInf;
using StoneMenuInfo = ::StoneMenuInf;

namespace scene_resources {
// Resource lifecycle interfaces shared by scene orchestration and subsystem owners.
int initialize_hud();
EffectInf* create_effects(int view);
WeaponStoneInf* create_weapon_stone(int view);
StoneMenuInfo* create_stone_menu(int view);
int optional_step(); // Returns zero; purpose unknown.
int initialize_trophies();
void release_effects(int view);
void release_weapon_stone(int view);
// Callers pass zero; the value is not read.
void release_stone_menu(int view);
int release_hud();
int release_trophies();
} // namespace scene_resources

int initialize_shared_scene_resources();
int release_shared_scene_resources();

} // namespace th20
