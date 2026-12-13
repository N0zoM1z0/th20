#pragma once

class StoneMenuInf;

class EffectInf;
namespace th20 {

using EffectInfo = ::EffectInf;
class WeaponStoneInfo;
using StoneMenuInfo = ::StoneMenuInf;

namespace scene_resources {
// Resource lifecycle interfaces shared by scene orchestration and subsystem owners.
int initialize_hud();
EffectInfo* create_effects(int view);
WeaponStoneInfo* create_weapon_stone(int view);
StoneMenuInfo* create_stone_menu(int view);
int optional_step(); // Observed native helper returns zero; source identity open.
int initialize_trophies();
void release_effects(int view);
void release_weapon_stone(int view);
// The native caller passes zero; the current native callee does not read it.
void release_stone_menu(int view);
int release_hud();
int release_trophies();
} // namespace scene_resources

int initialize_shared_scene_resources();
int release_shared_scene_resources();

} // namespace th20
