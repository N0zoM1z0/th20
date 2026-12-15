#pragma once

#include "BulletValues.hpp"
#include "IntrusiveLink.hpp"
#include "TaskInfo.hpp"
#include <cstddef>
#include <memory_resource>
#include <vector>

namespace th20 {

class LaserHitDataInf;

// Aggregate view of the parameter flag word, also accessed through raw flags.
struct LaserParameterFlags { std::uint32_t word; };
static_assert(sizeof(LaserParameterFlags) == 4);

// Aggregate Type0 flag view used by the Infinite-to-Line segment transfer.
struct LaserType0FlagFields {
    std::uint32_t bit_0 : 1;
    std::uint32_t remaining_bits : 31;
};
static_assert(sizeof(LaserType0FlagFields) == 4);

// Type-0 line-laser parameters. initial_length seeds the live endpoint;
// initial_sound plays on creation and motion_sound on command/reflection events.
struct LaserType0Parameters {
    FVector position;
    float angle, length, initial_length, length_limit, width, speed;
    std::uint32_t type, color;
    float radial_offset;
    std::uint32_t command_index;
    union { LaserType0FlagFields flags_alias_34; std::uint32_t flags; };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t initial_sound, motion_sound, view_index;
    LaserType0Parameters() noexcept;
    ~LaserType0Parameters();
    LaserType0Parameters& operator=(const LaserType0Parameters&);
};
struct LaserType1Parameters {
    FVector position, velocity;
    float angle, angular_velocity, length_limit, length, width, growth_speed;
    std::int32_t delay, grow_time, sustain_time, shrink_time, sound, alternate_sound;
    std::uint32_t handle;
    float radial_offset;
    std::uint32_t command_index, type, color;
    union { std::uint32_t flags; LaserParameterFlags flags_alias_5c; };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t view_index;
    LaserType1Parameters() noexcept;
    ~LaserType1Parameters();
    LaserType1Parameters& operator=(const LaserType1Parameters&);
};
struct CurveEquationInf;
using CurveNode = CurveEquationInf;
struct LaserType2Flags { std::uint32_t word; };
struct LaserType2Parameters {
    FVector position;
    float angle, width, speed;
    std::uint32_t type, color, count;
    float radial_offset;
    LaserType2Flags flags;
    std::pmr::vector<BulletCommand> commands;
    std::int32_t sound, motion_sound;
    std::uint32_t command_index;
    CurveNode* path;
    float time;
    std::uint32_t split_marker, trail_mode;
    std::int32_t view_index;
    LaserType2Parameters() noexcept;
    LaserType2Parameters(const LaserType2Parameters& other);
    LaserType2Parameters operator=(const LaserType2Parameters& other);
    ~LaserType2Parameters();
};
struct LaserType3Parameters {
    FVector position, velocity;
    float angle, angular_velocity, length, width;
    std::uint32_t handle, color;
    float radial_offset;
    std::uint32_t delay;
    union {
        std::uint32_t flags;
        LaserParameterFlags flags_alias_38;
        struct {
            std::uint32_t bit_0 : 1;
            std::uint32_t remaining_bits : 31;
        } flag_fields;
    };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t view_index;
    LaserType3Parameters() noexcept;
    ~LaserType3Parameters();
    LaserType3Parameters& operator=(const LaserType3Parameters&);
};

class SprtGroupInf;
class LaserDataInf;
struct Context;

// Native LaserInf owns an observed list; individual LaserDataInf bodies are separate.
class LaserInf : public TaskInf {
public:
    IntrusiveList<LaserDataInf> active;
    std::uint32_t count;
    std::uint32_t next_handle;
    FVector cancel_position;
    FVector cancel_size;
    SprtGroupInf* file;
    std::uint32_t hit_weight;
    std::int32_t view_index;
    Context* context;

    LaserInf() noexcept;
    ~LaserInf() override;
    std::int32_t initialize(std::int32_t index);
    static std::int32_t update_callback(void* owner);
    static std::int32_t draw_callback(void* owner);
    void select_context(std::int32_t index);
    LaserDataInf* find_laser(std::int32_t handle);
    std::int32_t cancel_all(std::int32_t mode, std::int32_t argument);
    std::int32_t cancel_near(const FVector& center, float radius,
                             std::int32_t mode, std::int32_t argument);
    std::int32_t cancel_in_rectangle(const FVector& center, const FVector& dimensions,
                                     float angle, std::int32_t mode, std::int32_t argument);
    std::int32_t reset_all_lasers();
    void register_laser(LaserDataInf* chosen);
    void unlink_laser(LaserDataInf* chosen);
    void destroy_lasers();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t create_laser(std::int32_t type, const void* parameters);
};

LaserInf* laser_controller(std::int32_t index);
LaserInf* create_laser_controller(std::int32_t index);

static_assert(sizeof(LaserType2Flags) == 4);
#if defined(_M_IX86)
static_assert(sizeof(LaserInf) == 0x58);
static_assert(offsetof(LaserInf, active) == 0x10);
static_assert(offsetof(LaserInf, cancel_position) == 0x30);
static_assert(offsetof(LaserInf, file) == 0x48);
static_assert(offsetof(LaserInf, context) == 0x54);
static_assert(sizeof(LaserType0Parameters) == 0x54);
static_assert(sizeof(LaserType1Parameters) == 0x74);
static_assert(sizeof(LaserType2Parameters) == 0x5c);
static_assert(sizeof(LaserType3Parameters) == 0x50);
// All four derived LaserDataInf parameter records share the native three-word
// lane at LaserDataInf+0x704 and the scalar lane at LaserDataInf+0x714, although their
// type-specific meanings differ (velocity/vector vs. angle/width/etc.).
static_assert(offsetof(LaserType0Parameters, angle) == 0x0c);
static_assert(offsetof(LaserType0Parameters, initial_length) == 0x14);
static_assert(offsetof(LaserType1Parameters, velocity) == 0x0c);
static_assert(offsetof(LaserType2Parameters, angle) == 0x0c);
static_assert(offsetof(LaserType3Parameters, velocity) == 0x0c);
static_assert(offsetof(LaserType0Parameters, width) == 0x1c);
static_assert(offsetof(LaserType1Parameters, angular_velocity) == 0x1c);
static_assert(offsetof(LaserType2Parameters, color) == 0x1c);
static_assert(offsetof(LaserType3Parameters, angular_velocity) == 0x1c);
static_assert(offsetof(LaserType0Parameters, initial_sound) == 0x48);
static_assert(offsetof(LaserType0Parameters, motion_sound) == 0x4c);
static_assert(offsetof(LaserType0Parameters, commands) == 0x38);
static_assert(offsetof(LaserType1Parameters, alternate_sound) == 0x44);
static_assert(offsetof(LaserType1Parameters, commands) == 0x60);
static_assert(offsetof(LaserType2Parameters, flags) == 0x28);
static_assert(offsetof(LaserType2Parameters, commands) == 0x2c);
static_assert(offsetof(LaserType2Parameters, path) == 0x48);
static_assert(offsetof(LaserType3Parameters, radial_offset) == 0x30);
static_assert(offsetof(LaserType3Parameters, flags) == 0x38);
static_assert(offsetof(LaserType3Parameters, commands) == 0x3c);
#endif

// The four native beam vtables (571148, 571214, 5712E8, 571374) all
// contain 34 entries. The slots named below have independently observed
// consumers; unresolved slots remain abstract and have no invented behavior.
// Layout is deliberately partial until the complete LaserDataInf lifetimes are
// recovered. Its participating fields match the actual native offsets.
// The 24 per-laser extended commands. Its native constructor at 0x004C81F0
// builds the slots; at() folds with the identical Bullet accessor.
struct LaserExtendedCommands {
    ExtendedCommand slots[24];
    LaserExtendedCommands() noexcept;
    ExtendedCommand& at(std::int32_t index);
};

#if defined(_M_IX86)
#pragma pack(push, 4)
#endif
class LaserDataInf {
public:
    // Native 0x6F8-byte common prefix; derived constructors replace the base vtable.
    LaserDataInf() noexcept;
    void select_context(std::int32_t index);
    virtual void set_position(const FVector&);            // slot 00
    virtual void point_at_distance(float, FVector&);      // slot 04
    virtual void run_commands();
    virtual void set_parameter_flag(std::uint32_t);       // slot 0C; common no-op for Line/Curve/Infinite
    virtual std::int32_t build_hit_records(LaserHitDataInf* output); // slot 10
    virtual std::int32_t initialize_laser(const void* parameters); // Native slot +0x14; returns negative on failure
    virtual std::int32_t advance();
    virtual std::int32_t update();                    // slot 1C
    virtual std::int32_t draw();                      // slot 20
    virtual std::int32_t release_resources();
    virtual std::int32_t count_rectangle_hits(
        const FVector& center, const FVector& size, float direction,
        std::int32_t mode, std::int32_t argument, std::int32_t* enemy_overlap); // slot 28
    virtual std::int32_t cancel_rectangle(const FVector&, const FVector&,
                                          float, std::int32_t, std::int32_t); // slot 2C
    // The native Beam vtable inherits this no-op default; the three other
    // concrete LaserDataInf families override the slot with segment cancellation.
    virtual std::int32_t cancel_circle(const FVector&, float,
                                       std::int32_t, std::int32_t); // slot 30
    virtual std::int32_t cancel_polygon(const FVector& center, float radius,
                                       float direction, std::int32_t sides,
                                       std::int32_t mode, std::int32_t argument); // slot 34
    virtual std::int32_t cancel_segments(std::uint8_t* segment_mask,
                                        std::int32_t segment_count); // slot 38
    virtual std::int32_t cancel_ellipse(const FVector& center, float axis_x,
                                      float axis_y, float direction,
                                      std::int32_t mode, std::int32_t argument); // slot 3C
    virtual std::int32_t cancel_star(const FVector& center, float radius_a,
                                   float radius_b, float direction, std::int32_t sides,
                                   std::int32_t mode, std::int32_t argument); // slot 40
    virtual std::int32_t erase(std::int32_t, std::int32_t); // slot 44
    virtual std::int32_t proximity(const FVector&, float); // slot 48
    virtual std::int32_t check_player_collision(std::int32_t mode); // slot 4C
    void set_angle(float value);
    void set_width(float value);
    void set_speed(float value);
    void set_infinite_velocity(const FVector& value);
    void set_infinite_angular_velocity(float value);
    void set_handle(std::uint32_t value);
    virtual std::int32_t advance_command0();
    virtual std::int32_t advance_command1();      // slot 54; base returns 0
    virtual std::int32_t advance_command10();     // slot 58; base returns 0
    virtual std::int32_t advance_command2();      // slot 5C; base returns 0
    virtual std::int32_t advance_command3();      // slot 60; base returns 0
    virtual std::int32_t advance_command3_fixed_angle();
    virtual std::int32_t advance_command3_aimed();
    virtual std::int32_t reflect_at_bounds();
    virtual std::int32_t wrap_screen();
    virtual std::int32_t unused_command_stepper();
    virtual std::int32_t advance_command7();
    virtual std::int32_t advance_command11();
    virtual LaserDataInf* clone();
    virtual ~LaserDataInf();                                     // slot 84

    std::uint32_t unread_header_word;
    IntrusiveLink<LaserDataInf> link;                            // +08
    // The 24 actual 64-byte command records are constructed by the native
    // base constructor before its final whole-prefix zeroing pass.
    union {
        std::uint32_t flags;
        struct {
            std::uint32_t reserved_0 : 4;
            std::uint32_t bit_4 : 1;
            std::uint32_t reserved_5 : 27;
        } flag_fields;
        struct {
            std::uint32_t updated : 1;
            std::uint32_t retirement_phase : 2;
            std::uint32_t collision_only : 1;
            std::uint32_t remaining : 28;
        } frame_flags;
    };
    std::int32_t state;
    std::uint32_t kind;
    Timer age;
    Timer graze_timer, path_time;
    FVector position, velocity;
    float angle, length, width, speed, start_offset;
    union { std::uint32_t frame_time_scale_bits; float frame_time_scale; };
    union { std::uint32_t time_scale_bits; float time_scale; };
    std::uint32_t handle;
    LaserExtendedCommands commands;
    std::uint32_t command_index, unread_command_word;
    union {
        std::uint64_t active_commands;
        struct { std::uint32_t low, high; } active_command_words;
        struct {
            std::uint32_t low;
            std::uint32_t scale_speed_command_bit : 1;
            std::uint32_t graze_tint_suppressed : 1;
            std::uint32_t remaining_command_bits : 30;
        } active_command_fields;
    };
    // The native constructor clears this two-word record together.
    union {
        struct { std::uint32_t unread_pair_low, unread_pair_high; };
        struct { std::uint32_t low, high; } unread_pair_words;
    };
    std::uint32_t loop_counter;
    Timer offscreen_grace_timer, offscreen_hold_timer;
    std::uint32_t cancel_protection_frames, graze_color, graze_frames;
    LaserHitDataInf* hit_data;
    std::uint32_t hit_capacity, hit_count;
    std::int32_t bullet_type; // signed laser-family discriminator (+0x6E4)
    std::uint32_t color_index;
    std::int32_t view_index;
    Context* context;
    std::uint32_t unread_tail_word;
};
#if defined(_M_IX86)
#pragma pack(pop)
#endif

#if defined(_M_IX86)
static_assert(sizeof(LaserDataInf) == 0x6f8);
static_assert(offsetof(LaserDataInf, link) == 0x08);
static_assert(offsetof(LaserDataInf, age) == 0x28);
static_assert(offsetof(LaserDataInf, position) == 0x58);
static_assert(offsetof(LaserDataInf, velocity) == 0x64);
static_assert(offsetof(LaserDataInf, commands) == 0x90);
static_assert(offsetof(LaserDataInf, command_index) == 0x690);
static_assert(offsetof(LaserDataInf, active_commands) == 0x698);
static_assert(offsetof(LaserDataInf, offscreen_grace_timer) == 0x6ac);
static_assert(offsetof(LaserDataInf, cancel_protection_frames) == 0x6cc);
static_assert(offsetof(LaserDataInf, hit_data) == 0x6d8);
static_assert(offsetof(LaserDataInf, bullet_type) == 0x6e4);
static_assert(offsetof(LaserDataInf, color_index) == 0x6e8);
static_assert(offsetof(LaserDataInf, context) == 0x6f0);
static_assert(offsetof(LaserDataInf, unread_tail_word) == 0x6f4);
#endif

} // namespace th20
