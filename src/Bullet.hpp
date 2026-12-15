#pragma once
#include "TaskInfo.hpp"
#include "Angle.hpp"
#include "BulletValues.hpp"
#include "BulletExtendedCommands.hpp"
#include "AnimationHandle.hpp"
#include "IntrusiveLink.hpp"
#include "Interpolation.hpp"
#include "ShotMetadata.hpp"
#include "Context.hpp"
#include <memory>
#include <array>
#include <functional>
namespace th20 {
// EXACT-078: native BulletInf and its typed 2001-entry pool. Offset names
// retain unresolved roles; alignment gaps are supplied by actual members.
class SprtGroupInf;
struct BulletStyle;
// Native +88 is packed color consumed by effect parameters, not an ANM id.
// Its zero-construction head folds with other independent four-byte values.
struct BulletColor {
    std::uint32_t value;
    BulletColor();
    // Original 24-byte physical PackedColor word assignment at 0x0045D650
    // is shared by this genuine four-byte Bullet color owner: source roles
    // fold at one physical native head; no duplicate original byte credit.
    std::uint32_t operator=(std::uint32_t input);
    std::uint32_t get() const;
};
// The native low word has a two-bit cancellation effect mode in bits 11..12.
// Keep the full raw word for the existing independent flag consumers.
struct BulletFlags {
    union {
        std::uint32_t bits;
        struct {
            std::uint32_t bits_below_effect_mode : 11;
            std::uint32_t effect_mode : 2;
            std::uint32_t bits_above_effect_mode : 19;
        } fields;
    };
};
// Native 64-bit command flags also have a 32-bit low-word consumer in the
// original full Bullet boundary dispatcher; preserve both views and size.
struct BulletCommandFlags {
    union {
        std::uint64_t bits;
        struct { std::uint32_t low, high; } words;
        struct {
            std::uint32_t low;
            std::uint32_t high_bit_0 : 1;
            std::uint32_t high_bit_1 : 1;
            std::uint32_t high_reserved : 30;
        } fields;
    };
};
struct Bullet {
    IntrusiveLink<Bullet> link;
    BulletFlags flags;
    std::int32_t collision_cooldown;
    SprtInf* animation;
    float speed,initial_speed;
    std::uint32_t index;
    // Raw 32-bit value copied by ECL extended-command opcode 15. Its native
    // writer and Bullet lifetime resets are known; no gameplay reader has
    // been identified, so keep the name limited to the observed role.
    std::uint32_t script_parameter;
    std::uint32_t command_index;
    std::int32_t cancel_script;
    std::uint32_t extended_command_index,command_loop_remaining;
    std::int32_t sound_effect_index;
    std::uint32_t draw_group;
    float scale;
    std::int16_t bullet_type,bullet_color_index;
    std::int32_t state;
    std::uint32_t unread_word_after_state;
    BulletStyle* style;
    SprtID animation_handle;
    Bullet* draw_next;
    FVector position,velocity;
    Vector2 size;
    Angle angle;
    BulletColor color;
    BulletCommandFlags command_flags;
    std::shared_ptr<ShotMetadata> metadata;
    BulletExtendedCommands commands;
    VectorInterpolation position_interpolation;
    FloatInterpolation scale_interpolation;
    Timer graze_timer,graze_contact_timer,graze_absence_timer;
    std::uint32_t graze_interval,graze_charges;
    Timer time_scale,secondary_time_scale,state_timer,lifetime_timer;
    std::uint32_t unread_word_after_timers;
    std::int32_t view_index;
    Context* context;
    std::int32_t type() const;
    std::int32_t color_index() const;
    FVector& position_ref();
    SprtInf* animation_ref();
    void set_time_scale(float value);
    // Native callback leaves at 0x0049C760 and 0x0049C260.
    void set_collision_cooldown_to_ten();
    void clear_collision_cooldown();
    Bullet();
    ~Bullet();
    void select_context(std::int32_t index);
    void deactivate();
    std::int32_t cancel(std::int32_t mode);
    std::int32_t advance_command9();
    std::int32_t step_update();
    std::int32_t update_physics();
    std::int32_t advance_command11();
    void run_extended_commands();
    std::int32_t process_collision(std::int32_t mode);
    std::int32_t advance_command0();
    std::int32_t advance_command2();
    std::int32_t advance_command3();
    std::int32_t advance_command7();
    std::int32_t advance_command8();
    std::int32_t wrap_screen();
    std::int32_t advance_command1();
    std::int32_t advance_command10();
    void cancel_drops(const FVector& position, std::int32_t mode);
    std::int32_t reflect_at_y_limit();
    std::int32_t reflect_at_upper_y();
    std::int32_t handle_boundary();
    std::int32_t reflect_at_right_x();
    std::int32_t reflect_at_left_x();
};
using BulletPool = std::array<Bullet,2001>;
using BulletHandles = std::array<SprtID,2001>;
class BulletInf final : public TaskInf {
public:
    Bullet* next_bullet;
    Bullet* draw_heads[6];
    Bullet* draw_tails[6];
    std::int32_t bullet_count;
    float safe_distance_squared;
    Vector2 reflection_bounds,unread_bounds_after_reflection;
    BulletPool pool;
    BulletHandles handles;
    IntrusiveList<Bullet> free,active;
    std::uint32_t age,item_counter,unread_counter_after_items,cancel_counter;
    SprtGroupInf* file;
    std::uint32_t unread_stage_word_first,unread_stage_word_second,unread_stage_word_third;
    std::int32_t view_index;
    Context* context;
    BulletInf() noexcept;
    // Callback registration and retirement use the live indexed Session Context.
    ~BulletInf() override;
    void enable() override;
    void disable() override;
    std::int32_t initialize(std::int32_t index);
    void reset_for_stage();
    void select_context(std::int32_t index);
    SprtGroupInf* animation_file() const;
    void set_reflection_bounds(float x, float y);
    void set_safe_distance_squared(float value);
    std::int32_t count();
    std::int32_t draw_group(std::int32_t group);
    std::int32_t draw_groups();
    std::int32_t rebuild_active_bullets();
    IntrusiveList<Bullet>& free_list();
    IntrusiveList<Bullet>& active_list();
    void store_cancel_handle(std::int32_t index, std::uint32_t value);
    SprtID get_cancel_handle(std::int32_t index);
    Vector2& reflection_bounds_ref();
    std::int32_t fire(const ShotParameters& parameters, std::shared_ptr<ShotMetadata> metadata);
    std::int32_t emit(const ShotParameters& parameters, std::shared_ptr<ShotMetadata> metadata,
                      int column, int row, float direction);
    std::int32_t cancel_all(std::int32_t mode);
    std::int32_t cancel_near(const FVector& center, float radius, std::int32_t mode);
    std::int32_t cancel_in_rectangle(const FVector& center, const FVector& dimensions,
                                     float direction, std::int32_t mode, std::uint32_t effects);
    std::int32_t cancel_near_limited(const FVector& center, float radius,
                                     std::int32_t mode, std::int32_t limit, std::uint32_t effects);
    std::int32_t cancel_near_if(const FVector& center, float radius,
                                std::function<std::int32_t(FVector&)> predicate);
};
BulletInf* bullet_controller(std::int32_t index);
#if defined(_M_IX86)
static_assert(sizeof(Bullet)==0x528);
// The 12,140-byte native command dispatcher reads these members directly.
// Keep its receiver ABI explicit rather than relying on the aggregate size.
static_assert(offsetof(Bullet,flags)==0x14);
static_assert(offsetof(Bullet,collision_cooldown)==0x18);
static_assert(offsetof(Bullet,animation)==0x1c);
static_assert(offsetof(Bullet,speed)==0x20);
static_assert(offsetof(Bullet,script_parameter)==0x2c);
static_assert(offsetof(Bullet,command_index)==0x30);
static_assert(offsetof(Bullet,cancel_script)==0x34);
static_assert(offsetof(Bullet,extended_command_index)==0x38);
static_assert(offsetof(Bullet,command_loop_remaining)==0x3c);
static_assert(offsetof(Bullet,sound_effect_index)==0x40);
static_assert(offsetof(Bullet,draw_group)==0x44);
static_assert(offsetof(Bullet,scale)==0x48);
static_assert(offsetof(Bullet,bullet_type)==0x4c);
static_assert(offsetof(Bullet,bullet_color_index)==0x4e);
static_assert(offsetof(Bullet,state)==0x50);
static_assert(offsetof(Bullet,animation_handle)==0x5c);
static_assert(offsetof(Bullet,draw_next)==0x60);
static_assert(offsetof(Bullet,command_flags)==0x90);
static_assert(sizeof(BulletCommandFlags)==8);
static_assert(sizeof(BulletFlags)==4);
static_assert(offsetof(Bullet,color)==0x88);
static_assert(offsetof(Bullet,style)==0x58);
static_assert(offsetof(Bullet,metadata)==0x98);
static_assert(offsetof(Bullet,position)==0x64);
static_assert(offsetof(Bullet,velocity)==0x70);
static_assert(offsetof(Bullet,size)==0x7c);
static_assert(offsetof(Bullet,angle)==0x84);
static_assert(offsetof(Bullet,commands)==0xa0);
static_assert(offsetof(Bullet,position_interpolation)==0x420);
static_assert(offsetof(Bullet,scale_interpolation)==0x474);
static_assert(offsetof(Bullet,graze_timer)==0x4a0);
static_assert(offsetof(Bullet,view_index)==0x51c);
static_assert(offsetof(Bullet,context)==0x520);
static_assert(sizeof(BulletInf)==0x286da8);
static_assert(offsetof(BulletInf,reflection_bounds)==0x4c);
static_assert(offsetof(BulletInf,pool)==0x60);
static_assert(offsetof(BulletInf,handles)==0x284e08);
static_assert(offsetof(BulletInf,free)==0x286d4c);
static_assert(offsetof(BulletInf,context)==0x286da0);
#endif
}
