#include "GameplayProtocol.hpp"
#include "StoneEnemyRecord.hpp"
#include "EnemyController.hpp"
#include "Session.hpp"
#include "Animation.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "ItemResourceOwners.hpp"
#include "BombPulse.hpp"
#include "ParticleEffectInfoLookup.hpp"

#include <algorithm>

namespace th20 {
namespace {
const char* attack_scripts[4][5] = {
    {"StoneAttackLevel_R1", "StoneAttackLevel_R2", "StoneAttackLevel_R3", "StoneAttackLevel_R4", "StoneAttackLevel_R5"},
    {"StoneAttackLevel_B1", "StoneAttackLevel_B2", "StoneAttackLevel_B3", "StoneAttackLevel_B4", "StoneAttackLevel_B5"},
    {"StoneAttackLevel_Y1", "StoneAttackLevel_Y2", "StoneAttackLevel_Y3", "StoneAttackLevel_Y4", "StoneAttackLevel_Y5"},
    {"StoneAttackLevel_G1", "StoneAttackLevel_G2", "StoneAttackLevel_G3", "StoneAttackLevel_G4", "StoneAttackLevel_G5"},
};


}

} // namespace th20

using namespace th20;

void EnemyInf::set_defeat_callback(std::function<std::int32_t(EnemyInf*)> action) { callback = action; }

void StoneEnemyInf::Start(EnemyID origin, std::int32_t color) {
    enemy_handle.value = origin.value;
    effect_timer = 0;
    stone_class = color;
    marker_animation = enemy_controller(0)->animation_file(2)->spawn("enemy", color + 319, FVector(0, 0, 0), 0.0f, -1, nullptr);
    {
        EffectParameters effect;
        effect.position = enemy_handle.position();
        effect.angle = 0;
        effect.angle_step = 0.06f;
        effect.length = 128.0f;
        std::uint32_t colors[4] = {0xffff0000, 0xff0000ff, 0xffffff00, 0xff00ff00};
        effect.color = colors[color];
        particle_effect_info_for_session(0)->spawn_effect(11, effect, nullptr);
    }
    (&marker_animation)->bind_owner(this);
    marker_animation.set_entry_callback_forward([](SprtInf* animation) {
        animation->set_position(static_cast<StoneEnemyRecord*>(animation->user_data)->enemy_handle_ref().position());
        return 0;
    });
    EnemyInf* enemy = origin.resolve();
    EnemySpawn spawn;
    spawn.position = FVector(0, 0, 0);
    if (enemy) spawn.script_variables = enemy->stone_counters();
    spawn.parent_identifier.value = origin.value;
    std::int32_t levels[4] = {
        player_record(0)->stone_level_red(), player_record(0)->stone_level_blue(),
        player_record(0)->stone_level_yellow(), player_record(0)->stone_level_green(),
    };
    level = levels[color];
    enemy = enemy_controller(0)->create(attack_scripts[color][level], spawn, enemy);
    switch (player_record(0)->stone_attack_variant() % 3) {
    case 0: enemy->stone_pattern().set_base_kind(item_type::bomb_piece); break;
    case 1: enemy->stone_pattern().set_base_kind(item_type::bomb_piece); break;
    case 2: enemy->stone_pattern().set_base_kind(item_type::life_piece); break;
    }

    switch (level) {
    case 0:
        enemy->stone_pattern().set_stone_count(1, 30);
        enemy->stone_pattern().set_stone_count(2, 30);
        enemy->stone_pattern().set_radii(64.0f, 64.0f);
        break;
    case 1:
        enemy->stone_pattern().set_stone_count(1, 33);
        enemy->stone_pattern().set_stone_count(2, 33);
        enemy->stone_pattern().set_radii(80.0f, 80.0f);
        break;
    case 2:
        enemy->stone_pattern().set_stone_count(1, 36);
        enemy->stone_pattern().set_stone_count(2, 36);
        enemy->stone_pattern().set_radii(88.0f, 88.0f);
        break;
    case 3:
        enemy->stone_pattern().set_stone_count(1, 39);
        enemy->stone_pattern().set_stone_count(2, 39);
        enemy->stone_pattern().set_radii(96.0f, 96.0f);
        break;
    case 4:
    default:
        enemy->stone_pattern().set_stone_count(1, 42);
        enemy->stone_pattern().set_stone_count(2, 42);
        enemy->stone_pattern().set_radii(112.0f, 112.0f);
        break;
    }
    switch (color) {
    case stone_color::red: player_record(0)->add_stone_red(1); break;
    case stone_color::blue: player_record(0)->add_stone_blue(1); break;
    case stone_color::yellow: player_record(0)->add_stone_yellow(1); break;
    case stone_color::green: player_record(0)->add_stone_green(1);
    }
    player_record(0)->add_stone_total(1);
    enemy->set_defeat_callback([this](EnemyInf* defeated) {
        bullet_controller(0)->cancel_near_limited(defeated->position_ref(), 320.0f, 0, 99999, 0);
        laser_controller(0)->cancel_near(defeated->position_ref(), 320.0f, 0, 1);
        switch (stone_class) {
        case stone_color::red: player_record(0)->add_red_stone_level(1); break;
        case stone_color::blue: player_record(0)->add_blue_stone_level(1); break;
        case stone_color::yellow: player_record(0)->add_yellow_stone_level(1); break;
        case stone_color::green: player_record(0)->add_green_stone_level(1);
        }
        if (player_record(0)->clamped_stone_gauge() >= player_record(0)->clamped_stone_gauge_threshold() / 2) {
            player_record(0)->set_stone_gauge(player_record(0)->clamped_stone_gauge_threshold() / 2);
        }
        player_record(0)->add_stone_limit(150);
        return 0;
    });
}
