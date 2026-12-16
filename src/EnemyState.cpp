#include "GameplayProtocol.hpp"
#include "EnemyState.hpp"

namespace th20 {

EnemyAnimationLink::EnemyAnimationLink() : handle(), offset(), parent(-1) {}

// Default-initialize the owner and parameters: their constructors run without
// the zeroing pass of value initialization.
EnemyQueuedRecord::EnemyQueuedRecord() : command_cursor(0), offset(), absolute_origin() {}

EnemyBounds::EnemyBounds() : x(0.0f), y(0.0f), width(0.0f), height(0.0f) {}

EnemyState::EnemyState() : identifier(), parent_identifier(), entity(nullptr),
    animations(), animation_file_index(0), main_animation_file(0), main_animation_script(0), base_animation_script(0), horizontal_direction(0),
    clear_group(0), animation_layer(0), collision_rotation(0.0f), slowdown(0.0f), unread_float_after_slowdown(0.0f),
    movement_slot(0), pending_damage(0), bomb_damage_scale(0.0f), difficulty(0), bomb_animation_script(0), saved_animation_script(0),
    hurtbox_size(), hitbox_size(), damage_source(), counters(), phase_timer(), lifetime_timer(),
    previous_motion(), combined_motion(), movements(), queued(), main_animation_extent(), movement_limit(),
    spawn_identifier(), health(), pattern(), defeat_sound(0), defeat_effect_script(0),
    defeat_effect_file(0), damage_flash_timer(0), unread_after_damage_flash(0), damage_sound(0), hit_feedback_amount(0),
    defeat_feedback_amount(0), boss_index(0), shot_safe_distance_squared(0.0f), defeat_reward(10), defeat_subroutine(-1),
    section(0), section_credit(0), invulnerable_timer(), hitbox_disabled_timer(), recent_damage_timer(), phases(),
    flags{}, mesh(nullptr), update_callback_mode(0), damage_callback(nullptr), update_callback(nullptr),
    collision_callback(nullptr), view_index(0), context(nullptr) {}

EnemyState::~EnemyState() = default;

bool EnemyState::is_stone_enemy() { return (flags.state_word >> enemy_state_flag::stone_enemy_bit) & 1u; }

int EnemyState::initialize() {
    movements.clear();
    auto& movement_records = movements;
    movement_records.resize(1);
    hit_feedback_amount = 20;
    defeat_feedback_amount = 3;
    damage_sound = -1;
    defeat_effect_script = 0;
    defeat_effect_script = 0; // The game stores this field twice.
    combined_motion.clear();
    hurtbox_size.x = 24.0f;
    hurtbox_size.y = 24.0f;
    hitbox_size.x = 24.0f;
    hitbox_size.y = 24.0f;
    collision_rotation = 0.0f;
    boss_index = -1;
    pattern.reset();
    phase_timer = 0;
    lifetime_timer = 0;
    invulnerable_timer = 0;
    hitbox_disabled_timer = 0;
    animation_layer = 1;
    defeat_subroutine = -1;
    slowdown = 0.0f;
    unread_float_after_slowdown = 0.0f;
    health.reset();
    phases.clear();
    auto& animation_records = animations;
    animation_records.resize(1);
    bomb_damage_scale = 1.0f;
    section_credit = 0;
    return 0;
}

void EnemyState::combine_movements() {
    FVector total;
    for (auto& movement : movements) total += movement.motion.position_ref();
    total -= combined_motion.position_ref();
    auto& combined = combined_motion;
    combined.set_motion_vector(total);
    combined_motion.update_position();
    if ((flags.state_word >> enemy_state_flag::movement_limited_bit) & 1u) {
        if (combined_motion.position_x() < movement_limit.x - movement_limit.width / 2.0f) {
            auto& motion = combined_motion;
            motion.set_position_x(movement_limit.x - movement_limit.width / 2.0f);
        } else if (combined_motion.position_x() > movement_limit.width / 2.0f + movement_limit.x) {
            auto& motion = combined_motion;
            motion.set_position_x(movement_limit.width / 2.0f + movement_limit.x);
        }
        if (combined_motion.position_y() < movement_limit.y - movement_limit.height / 2.0f) {
            auto& motion = combined_motion;
            motion.set_position_y(movement_limit.y - movement_limit.height / 2.0f);
        } else if (combined_motion.position_y() > movement_limit.height / 2.0f + movement_limit.y) {
            auto& motion = combined_motion;
            motion.set_position_y(movement_limit.height / 2.0f + movement_limit.y);
        }
        total = combined_motion.position_ref();
        int index = 0;
        for (auto& movement : movements) {
            if (index > 0) total -= movement.motion.position_ref();
            ++index;
        }
        auto& records = movements;
        records[0].motion.set_position(total);
    }
}

} // namespace th20
