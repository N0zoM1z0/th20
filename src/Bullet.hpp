#pragma once
#include "TaskInfo.hpp"
#include "Angle.hpp"
#include "BulletValues.hpp"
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
class AnimationFile;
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
            std::uint32_t lower_11 : 11;
            std::uint32_t effect_mode : 2;
            std::uint32_t upper_19 : 19;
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
struct BulletExtendedCommands {
    ExtendedCommand slots[14];
    BulletExtendedCommands() noexcept;
    ExtendedCommand& at(std::int32_t index);
};
// C++14 sequencing helpers; definitions live in a dedicated /GL translation unit.
__forceinline void __fastcall set_default_screen_width_cxx14(BulletExtendedCommands& commands);
__forceinline void __fastcall set_default_screen_height_cxx14(BulletExtendedCommands& commands);
struct Bullet {
    IntrusiveLink<Bullet> link;
    BulletFlags flags;
    std::int32_t collision_cooldown;
    Animation* animation;
    float speed,field_24;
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
    std::uint32_t field_54;
    BulletStyle* style;
    AnimationHandle animation_handle;
    Bullet* draw_next;
    Vector3 position,velocity;
    Vector2 size;
    Angle angle;
    BulletColor color;
    BulletCommandFlags command_flags;
    std::shared_ptr<ShotMetadata> metadata;
    BulletExtendedCommands commands;
    VectorInterpolation interpolation_420;
    FloatInterpolation interpolation_474;
    Timer timer_4a0,timer_4b0,timer_4c0;
    std::uint32_t field_4d0,field_4d4;
    Timer timer_4d8,timer_4e8,timer_4f8,timer_508;
    std::uint32_t field_518;
    std::int32_t view_index;
    Context* context;
    std::int32_t type() const;
    std::int32_t color_index() const;
    Vector3& position_ref();
    Animation* animation_ref();
    void set_timer_4d8(float value);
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
    void cancel_drops(const Vector3& position, std::int32_t mode);
    std::int32_t reflect_at_y_limit();
    std::int32_t reflect_at_upper_y();
    std::int32_t handle_boundary();
    std::int32_t reflect_at_right_x();
    std::int32_t reflect_at_left_x();
};
using BulletPool = std::array<Bullet,2001>;
using BulletHandles = std::array<AnimationHandle,2001>;
class BulletController final : public TaskInfo {
public:
    Bullet* next_bullet;
    Bullet* draw_heads[6];
    Bullet* draw_tails[6];
    std::int32_t bullet_count;
    float field_48;
    Vector2 vector_4c,vector_54;
    BulletPool pool;
    BulletHandles handles;
    IntrusiveList<Bullet> free,active;
    std::uint32_t age,item_counter,field_286d84,cancel_counter;
    AnimationFile* file;
    std::uint32_t field_286d90,field_286d94,field_286d98;
    std::int32_t view_index;
    Context* context;
    BulletController() noexcept;
    // Callback registration and retirement use the live indexed Session Context.
    ~BulletController() override;
    void enable() override;
    void disable() override;
    std::int32_t initialize(std::int32_t index);
    void reset_for_stage();
    void select_context(std::int32_t index);
    AnimationFile* animation_file() const;
    void set_vector_4c(float x, float y);
    void set_scalar_48(float value);
    std::int32_t count();
    std::int32_t draw_group(std::int32_t group);
    std::int32_t draw_groups();
    std::int32_t rebuild_active_bullets();
    IntrusiveList<Bullet>& free_list();
    IntrusiveList<Bullet>& active_list();
    void store_cancel_handle(std::int32_t index, std::uint32_t value);
    AnimationHandle get_cancel_handle(std::int32_t index);
    Vector2& vector_4c_ref();
    std::int32_t fire(const ShotParameters& parameters, std::shared_ptr<ShotMetadata> metadata);
    std::int32_t emit(const ShotParameters& parameters, std::shared_ptr<ShotMetadata> metadata,
                      int column, int row, float direction);
    std::int32_t cancel_all(std::int32_t mode);
    std::int32_t cancel_near(const Vector3& center, float radius, std::int32_t mode);
    std::int32_t cancel_in_rectangle(const Vector3& center, const Vector3& dimensions,
                                     float direction, std::int32_t mode, std::uint32_t effects);
    std::int32_t cancel_near_limited(const Vector3& center, float radius,
                                     std::int32_t mode, std::int32_t limit, std::uint32_t effects);
    std::int32_t cancel_near_if(const Vector3& center, float radius,
                                std::function<std::int32_t(Vector3&)> predicate);
};
BulletController* bullet_controller(std::int32_t index);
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
static_assert(offsetof(Bullet,interpolation_420)==0x420);
static_assert(offsetof(Bullet,interpolation_474)==0x474);
static_assert(offsetof(Bullet,timer_4a0)==0x4a0);
static_assert(offsetof(Bullet,view_index)==0x51c);
static_assert(offsetof(Bullet,context)==0x520);
static_assert(sizeof(BulletController)==0x286da8);
static_assert(offsetof(BulletController,vector_4c)==0x4c);
static_assert(offsetof(BulletController,pool)==0x60);
static_assert(offsetof(BulletController,handles)==0x284e08);
static_assert(offsetof(BulletController,free)==0x286d4c);
static_assert(offsetof(BulletController,context)==0x286da0);
#endif
}
