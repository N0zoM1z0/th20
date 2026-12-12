#include "HitCtrlInf.hpp"
#include "Bomb.hpp"
#include "EnemyController.hpp"
#include "Player.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
extern const float native_two;

int __cdecl apply_shot_hit(DamageRegion* region, const Vector3& position,
                           const Vector2* size, float direction, float radius) {
    PlayerShot* shot = region->player_shot();
    [[maybe_unused]] Vector3 contact = position;
    if (shot->field_4c) {
        int damage = (shot->*shot->field_4c)(position, size, direction, radius);
        return damage;
    }
    return shot->finish_hit();
}

int __cdecl apply_single_damage(DamageRegion* region, const Vector3& position,
                                const Vector2*, float, float) {
    PlayerShot* shot = region->player_shot();
    Vector3 contact = region->position() + position;
    contact /= native_two;
    contact.z = 0.0f;
    int damage = shot->field_ac;
    shot->field_ac = 1;
    return damage;
}

namespace {
using HitCallback = int (__cdecl*)(DamageRegion*, const Vector3&, const Vector2*, float, float);
const HitCallback damage_callbacks[] = {nullptr, &apply_shot_hit, &apply_single_damage};
}

int HitCtrlInf::query_damage(const Vector3& position, const Vector2* bounds, float angle, float radius,
                             int* secondary_damage, Vector3* impact, int preview, EnemyHandle target) {
    if (!context->player()->frame_changed()) return 0;
    int total = 0;
    int damage = context->bomb_controller()->event(&position, bounds);
    if (secondary_damage) {
        *secondary_damage = 0;
        if (damage > 0) *secondary_damage = 1;
    }
    total += damage;
    int group_seen[4] = {0, 0, 0, 0};
    int group_raw_damage[4] = {0, 0, 0, 0};
    int group_applied_damage[4] = {0, 0, 0, 0};
    // The native traversal counts each observed link before applying the filters.
    [[maybe_unused]] int visits = 0;
    {
        auto& list = active;
        for (auto it = list.begin(), *end = list.end(); it.differs(end); it.advance()) {
            auto* link = it.get();
            ++visits;
            if (!link->node_access()->timer.every(link->node_access()->value_a0)) continue;
            if (link->node_access()->cooldown > 0) continue;
            if (!link->node_access()->damage) continue;
            if (!link->node_access()->intersects(&position, bounds, angle, radius)) continue;
            if (link->node_access()->group > 0 && link->node_access()->group <= 4) {
                if (group_seen[link->node_access()->group - 1] &&
                    group_raw_damage[link->node_access()->group - 1] > link->node_access()->damage) continue;
                group_seen[link->node_access()->group - 1] = 1;
                total -= group_applied_damage[link->node_access()->group - 1];
                group_raw_damage[link->node_access()->group - 1] = link->node_access()->damage;
            }
            if (target.get()) {
                if (link->node_access()->target.get() == target.get()) continue;
                link->node_access()->target = target.get();
                auto* enemy = target.resolve();
                if (enemy && link->node_access()->flags.fields.bit5) {
                    enemy->health_value()->force_defeat();
                    continue;
                }
            }
            if (secondary_damage && link->node_access()->flags.fields.bit4) *secondary_damage = 1;
            DamageRegion* region = link->node_access();
            if (link->node_access()->value_9c < 9999999 &&
                link->node_access()->value_9c <= link->node_access()->value_98) {
                // The original continues with the saved region and re-reads the link.
                link->node_access()->retire();
            }
            damage = region->damage;
            if (!preview) {
                region->value_98 += link->node_access()->damage;
                if (region->value_b4) {
                    region->animation.value = target.value;
                    int result = damage_callbacks[region->value_b4](link->node_access(), position, bounds, angle, radius);
                    if (result >= 0) damage = result;
                }
            }
            if (region->group > 0 && region->group <= 4) group_applied_damage[region->group - 1] = damage;
            total += damage;
            if (impact) *impact = region->motion.operator Vector3();
            if (total > 0) {
                auto* enemy = context->enemy_controller()->find(target.get());
                if (enemy) {
                    Vector3 reward_position = region->motion.position_ref() - position;
                    reward_position /= native_two;
                    reward_position += position;
                    weapon_stone_info(0)->record_damage(&reward_position,
                        !enemy->reward_multiplier_enabled() ? total : total * 10, 13);
                    if (region->flags.fields.bit6) enemy->set_damage_marker(1);
                }
            }
        }
    }
    if (total > context->player()->damage_limit()) total = context->player()->damage_limit();
    if (!preview && total != 0) session.add_score(total / 10 + 10);
    return total;
}
}
