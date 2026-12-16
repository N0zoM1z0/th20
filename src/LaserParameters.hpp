#pragma once

#include "BulletValues.hpp"
#include "IntrusiveLink.hpp"
#include "TaskInfo.hpp"
#include <cstddef>
#include <memory_resource>
#include <vector>

namespace th20 {

class LaserHitDataInf;

// Parameter flag word.
struct LaserParameterFlags { std::uint32_t word; };
static_assert(sizeof(LaserParameterFlags) == 4);

// Type-0 flag fields used by the Infinite-to-Line segment transfer.
struct LineLaserFlagFields {
    std::uint32_t bullet_spawned : 1;
    std::uint32_t full_length_hitbox : 1;
    std::uint32_t : 30;
};
static_assert(sizeof(LineLaserFlagFields) == 4);

// Type-0 line-laser parameters. initial_length seeds the live endpoint;
// initial_sound plays on creation and motion_sound on command/reflection events.
struct LineLaserParameters {
    FVector position;
    float angle, length, initial_length, length_limit, width, speed;
    std::uint32_t type, color;
    float radial_offset;
    std::uint32_t command_index;
    union { LineLaserFlagFields flag_fields; std::uint32_t flags; };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t initial_sound, motion_sound, view_index;
    LineLaserParameters() noexcept;
    ~LineLaserParameters();
    LineLaserParameters& operator=(const LineLaserParameters&);
};
struct InfiniteLaserParameters {
    FVector position, velocity;
    float angle, angular_velocity, length_limit, length, width, growth_speed;
    std::int32_t delay, grow_time, sustain_time, shrink_time, sound, alternate_sound;
    std::uint32_t handle;
    float radial_offset;
    std::uint32_t command_index, type, color;
    union { std::uint32_t flags; LaserParameterFlags flag_word; };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t view_index;
    InfiniteLaserParameters() noexcept;
    ~InfiniteLaserParameters();
    InfiniteLaserParameters& operator=(const InfiniteLaserParameters&);
};
struct CurveEquationInf;
using CurveNode = CurveEquationInf;
struct CurveLaserFlags { std::uint32_t word; };
struct CurveLaserParameters {
    FVector position;
    float angle, width, speed;
    std::uint32_t type, color, count;
    float radial_offset;
    CurveLaserFlags flags;
    std::pmr::vector<BulletCommand> commands;
    std::int32_t sound, motion_sound;
    std::uint32_t command_index;
    CurveNode* path;
    float time;
    std::uint32_t split_marker, trail_mode;
    std::int32_t view_index;
    CurveLaserParameters() noexcept;
    CurveLaserParameters(const CurveLaserParameters& other);
    CurveLaserParameters operator=(const CurveLaserParameters& other);
    ~CurveLaserParameters();
};
struct BeamLaserParameters {
    FVector position, velocity;
    float angle, angular_velocity, length, width;
    std::uint32_t handle, color;
    float radial_offset;
    std::uint32_t delay;
    union {
        std::uint32_t flags;
        LaserParameterFlags flag_word;
        struct {
            std::uint32_t parameter_flag : 1;
            std::uint32_t : 31;
        } flag_fields;
    };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t view_index;
    BeamLaserParameters() noexcept;
    ~BeamLaserParameters();
    BeamLaserParameters& operator=(const BeamLaserParameters&);
};

class SprtGroupInf;
class LaserDataInf;
struct Context;

// Laser controller task; owns the list of active lasers.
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

static_assert(sizeof(CurveLaserFlags) == 4);
#if defined(_M_IX86)
static_assert(sizeof(LaserInf) == 0x58);
static_assert(offsetof(LaserInf, active) == 0x10);
static_assert(offsetof(LaserInf, cancel_position) == 0x30);
static_assert(offsetof(LaserInf, file) == 0x48);
static_assert(offsetof(LaserInf, context) == 0x54);
static_assert(sizeof(LineLaserParameters) == 0x54);
static_assert(sizeof(InfiniteLaserParameters) == 0x74);
static_assert(sizeof(CurveLaserParameters) == 0x5c);
static_assert(sizeof(BeamLaserParameters) == 0x50);
// Each laser class stores its record as parameters. In all four records,
// offset 0x0C holds a three-word field and offset 0x1C a scalar; their meaning
// depends on the type (velocity or vector, angle, width and so on).
static_assert(offsetof(LineLaserParameters, angle) == 0x0c);
static_assert(offsetof(LineLaserParameters, initial_length) == 0x14);
static_assert(offsetof(InfiniteLaserParameters, velocity) == 0x0c);
static_assert(offsetof(CurveLaserParameters, angle) == 0x0c);
static_assert(offsetof(BeamLaserParameters, velocity) == 0x0c);
static_assert(offsetof(LineLaserParameters, width) == 0x1c);
static_assert(offsetof(InfiniteLaserParameters, angular_velocity) == 0x1c);
static_assert(offsetof(CurveLaserParameters, color) == 0x1c);
static_assert(offsetof(BeamLaserParameters, angular_velocity) == 0x1c);
static_assert(offsetof(LineLaserParameters, initial_sound) == 0x48);
static_assert(offsetof(LineLaserParameters, motion_sound) == 0x4c);
static_assert(offsetof(LineLaserParameters, commands) == 0x38);
static_assert(offsetof(InfiniteLaserParameters, alternate_sound) == 0x44);
static_assert(offsetof(InfiniteLaserParameters, commands) == 0x60);
static_assert(offsetof(CurveLaserParameters, flags) == 0x28);
static_assert(offsetof(CurveLaserParameters, commands) == 0x2c);
static_assert(offsetof(CurveLaserParameters, path) == 0x48);
static_assert(offsetof(BeamLaserParameters, radial_offset) == 0x30);
static_assert(offsetof(BeamLaserParameters, flags) == 0x38);
static_assert(offsetof(BeamLaserParameters, commands) == 0x3c);
#endif

// The 24 per-laser extended commands, built by the constructor at
// 0x004C81F0. at() shares its body with the Bullet accessor.
struct LaserExtendedCommands {
    ExtendedCommand slots[24];
    LaserExtendedCommands() noexcept;
    ExtendedCommand& at(std::int32_t index);
};

#if defined(_M_IX86)
#pragma pack(push, 4)
#endif
// Base of the four laser types; their vtables (0x00571148, 0x00571214,
// 0x005712E8, 0x00571374) each have 34 entries.
class LaserDataInf {
public:
    // Builds the 0x6F8-byte common part; derived constructors replace the vtable.
    LaserDataInf() noexcept;
    void select_context(std::int32_t index);
    virtual void set_position(const FVector&);            // slot 00
    virtual void point_at_distance(float, FVector&);      // slot 04
    virtual void run_commands();
    virtual void set_parameter_flag(std::uint32_t);       // slot 0C; common no-op for Line/Curve/Infinite
    virtual std::int32_t build_hit_records(LaserHitDataInf* output); // slot 10
    virtual std::int32_t initialize_laser(const void* parameters); // slot 14; returns negative on failure
    virtual std::int32_t advance();
    virtual std::int32_t update();                    // slot 1C
    virtual std::int32_t draw();                      // slot 20
    virtual std::int32_t release_resources();
    virtual std::int32_t count_rectangle_hits(
        const FVector& center, const FVector& size, float direction,
        std::int32_t mode, std::int32_t argument, std::int32_t* enemy_overlap); // slot 28
    virtual std::int32_t cancel_rectangle(const FVector&, const FVector&,
                                          float, std::int32_t, std::int32_t); // slot 2C
    // No-op for Beam; the other three types cancel segments.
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
    void set_handle(std::uint32_t value);
    virtual std::int32_t advance_initial_speed_transition();
    virtual std::int32_t advance_velocity_delta();      // slot 54; base returns 0
    virtual std::int32_t advance_target_speed_delta();     // slot 58; base returns 0
    virtual std::int32_t advance_speed_angle_delta();      // slot 5C; base returns 0
    virtual std::int32_t advance_repeated_speed_angle();      // slot 60; base returns 0
    virtual std::int32_t advance_repeated_speed_angle_fixed();
    virtual std::int32_t advance_repeated_speed_angle_aimed();
    virtual std::int32_t reflect_at_bounds();
    virtual std::int32_t wrap_screen();
    virtual std::int32_t unused_command_stepper();
    virtual std::int32_t advance_homing_velocity();
    virtual std::int32_t advance_edge_lifetime();
    virtual LaserDataInf* clone();
    virtual ~LaserDataInf();                                     // slot 84

    std::uint32_t unread_header_word;
    IntrusiveLink<LaserDataInf> link;                            // +08
    // The 24 64-byte command records are constructed before the base
    // constructor zeroes the whole prefix.
    union {
        std::uint32_t flags;
        struct {
            std::uint32_t updated : 1;
            std::uint32_t retirement_phase : 2;
            std::uint32_t collision_only : 1;
            std::uint32_t path_frozen : 1;
            std::uint32_t advanced_this_frame : 1;
            std::uint32_t hit_records_built : 1;
            std::uint32_t wide_hitbox : 1;
            std::uint32_t : 24;
        } flag_fields;
        struct {
            std::uint32_t updated : 1;
            std::uint32_t retirement_phase : 2;
            std::uint32_t collision_only : 1;
            std::uint32_t path_frozen : 1;
            std::uint32_t advanced_this_frame : 1;
            std::uint32_t hit_records_built : 1;
            std::uint32_t wide_hitbox : 1;
            std::uint32_t : 24;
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
            std::uint32_t : 30;
        } active_command_fields;
    };
    // The constructor clears both words together.
    union {
        struct { std::uint32_t unread_pair_low, unread_pair_high; };
        struct { std::uint32_t low, high; } unread_pair_words;
    };
    std::uint32_t loop_counter;
    Timer offscreen_grace_timer, offscreen_hold_timer;
    std::uint32_t cancel_protection_frames, graze_color, graze_frames;
    LaserHitDataInf* hit_data;
    std::uint32_t hit_capacity, hit_count;
    std::int32_t bullet_type; // signed laser-family discriminator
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
