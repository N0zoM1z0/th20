#pragma once

#include "BulletValues.hpp"
#include "IntrusiveLink.hpp"
#include "TaskInfo.hpp"
#include <cstddef>
#include <memory_resource>
#include <vector>

namespace th20 {

struct LaserRuntimeState;

// Aggregate view of the parameter flag word, also accessed through raw flags.
struct LaserParameterFlags { std::uint32_t word; };
static_assert(sizeof(LaserParameterFlags) == 4);

// Aggregate Type0 flag view used by the Infinite-to-Line segment transfer.
struct LaserType0FlagFields {
    std::uint32_t bit_0 : 1;
    std::uint32_t upper_31 : 31;
};
static_assert(sizeof(LaserType0FlagFields) == 4);

// Type-0 line-laser parameters. initial_length seeds the live endpoint;
// initial_sound plays on creation and motion_sound on command/reflection events.
struct LaserType0Parameters {
    Vector3 position;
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
    Vector3 position, velocity;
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
struct LaserCurvePathState;
using CurveNode = LaserCurvePathState;
struct LaserType2Flags { std::uint32_t word; };
struct LaserType2Parameters {
    Vector3 position;
    float angle, width, speed;
    std::uint32_t type, color, count;
    float radial_offset;
    LaserType2Flags flags;
    std::pmr::vector<BulletCommand> commands;
    std::int32_t sound, motion_sound;
    std::uint32_t command_index;
    CurveNode* path;
    float time;
    std::uint32_t field_50, field_54;
    std::int32_t view_index;
    LaserType2Parameters() noexcept;
    LaserType2Parameters(const LaserType2Parameters& other);
    LaserType2Parameters operator=(const LaserType2Parameters& other);
    ~LaserType2Parameters();
};
struct LaserType3Parameters {
    Vector3 position, vector_0c;
    float angle, field_1c, field_20, field_24;
    std::uint32_t handle, field_2c;
    float field_30;
    std::uint32_t field_34;
    union {
        std::uint32_t flags;
        LaserParameterFlags flags_alias_38;
        struct {
            std::uint32_t bit_0 : 1;
            std::uint32_t upper_31 : 31;
        } flag_fields;
    };
    std::pmr::vector<BulletCommand> commands;
    std::int32_t view_index;
    LaserType3Parameters() noexcept;
    ~LaserType3Parameters();
    LaserType3Parameters& operator=(const LaserType3Parameters&);
};

class AnimationFile;
class Laser;
struct Context;

// Native LaserInf owns an observed list; individual Laser bodies are separate.
class LaserController : public TaskInfo {
public:
    IntrusiveList<Laser> active;
    std::uint32_t count;
    std::uint32_t next_handle;
    Vector3 cancel_position;
    Vector3 cancel_size;
    AnimationFile* file;
    std::uint32_t field_4c;
    std::int32_t view_index;
    Context* context;

    LaserController() noexcept;
    ~LaserController() override;
    std::int32_t initialize(std::int32_t index);
    static std::int32_t update_callback(void* owner);
    static std::int32_t draw_callback(void* owner);
    void select_context(std::int32_t index);
    Laser* find_laser(std::int32_t handle);
    std::int32_t cancel_all(std::int32_t mode, std::int32_t argument);
    std::int32_t cancel_near(const Vector3& center, float radius,
                             std::int32_t mode, std::int32_t argument);
    std::int32_t cancel_in_rectangle(const Vector3& center, const Vector3& dimensions,
                                     float angle, std::int32_t mode, std::int32_t argument);
    std::int32_t reset_all_lasers();
    void register_laser(Laser* chosen);
    void unlink_laser(Laser* chosen);
    void destroy_lasers();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t create_laser(std::int32_t type, const void* parameters);
};

LaserController* laser_controller(std::int32_t index);
LaserController* create_laser_controller(std::int32_t index);

static_assert(sizeof(LaserType2Flags) == 4);
#if defined(_M_IX86)
static_assert(sizeof(LaserController) == 0x58);
static_assert(offsetof(LaserController, active) == 0x10);
static_assert(offsetof(LaserController, cancel_position) == 0x30);
static_assert(offsetof(LaserController, file) == 0x48);
static_assert(offsetof(LaserController, context) == 0x54);
static_assert(sizeof(LaserType0Parameters) == 0x54);
static_assert(sizeof(LaserType1Parameters) == 0x74);
static_assert(sizeof(LaserType2Parameters) == 0x5c);
static_assert(sizeof(LaserType3Parameters) == 0x50);
// All four derived Laser parameter records share the native three-word
// lane at Laser+0x704 and the scalar lane at Laser+0x714, although their
// type-specific meanings differ (velocity/vector vs. angle/width/etc.).
static_assert(offsetof(LaserType0Parameters, angle) == 0x0c);
static_assert(offsetof(LaserType0Parameters, initial_length) == 0x14);
static_assert(offsetof(LaserType1Parameters, velocity) == 0x0c);
static_assert(offsetof(LaserType2Parameters, angle) == 0x0c);
static_assert(offsetof(LaserType3Parameters, vector_0c) == 0x0c);
static_assert(offsetof(LaserType0Parameters, width) == 0x1c);
static_assert(offsetof(LaserType1Parameters, angular_velocity) == 0x1c);
static_assert(offsetof(LaserType2Parameters, color) == 0x1c);
static_assert(offsetof(LaserType3Parameters, field_1c) == 0x1c);
static_assert(offsetof(LaserType0Parameters, initial_sound) == 0x48);
static_assert(offsetof(LaserType0Parameters, motion_sound) == 0x4c);
static_assert(offsetof(LaserType0Parameters, commands) == 0x38);
static_assert(offsetof(LaserType1Parameters, alternate_sound) == 0x44);
static_assert(offsetof(LaserType1Parameters, commands) == 0x60);
static_assert(offsetof(LaserType2Parameters, flags) == 0x28);
static_assert(offsetof(LaserType2Parameters, commands) == 0x2c);
static_assert(offsetof(LaserType2Parameters, path) == 0x48);
static_assert(offsetof(LaserType3Parameters, field_30) == 0x30);
static_assert(offsetof(LaserType3Parameters, flags) == 0x38);
static_assert(offsetof(LaserType3Parameters, commands) == 0x3c);
#endif

// The four native beam vtables (571148, 571214, 5712E8, 571374) all
// contain 34 entries. The slots named below have independently observed
// consumers; unresolved slots remain abstract and have no invented behavior.
// Layout is deliberately partial until the complete Laser lifetimes are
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
class Laser {
public:
    // Native 0x6F8-byte common prefix; derived constructors replace the base vtable.
    Laser() noexcept;
    void select_context(std::int32_t index);
    virtual void set_position(const Vector3&);            // slot 00
    virtual void point_at_distance(float, Vector3&);      // slot 04
    virtual void slot_08();
    virtual void set_parameter_flag(std::uint32_t);       // slot 0C; common no-op for Line/Curve/Infinite
    virtual std::int32_t build_hit_records(LaserRuntimeState* output); // slot 10
    virtual std::int32_t initialize_laser(const void* parameters); // Native slot +0x14; returns negative on failure
    virtual std::int32_t slot_18();
    virtual std::int32_t update();                    // slot 1C
    virtual std::int32_t draw();                      // slot 20
    virtual std::int32_t slot_24();
    virtual std::int32_t count_rectangle_hits(
        const Vector3& center, const Vector3& size, float direction,
        std::int32_t mode, std::int32_t argument, std::int32_t* enemy_overlap); // slot 28
    virtual std::int32_t cancel_rectangle(const Vector3&, const Vector3&,
                                          float, std::int32_t, std::int32_t); // slot 2C
    // The native Beam vtable inherits this no-op default; the three other
    // concrete Laser families override the slot with segment cancellation.
    virtual std::int32_t cancel_circle(const Vector3&, float,
                                       std::int32_t, std::int32_t); // slot 30
    virtual std::int32_t cancel_polygon(const Vector3& center, float radius,
                                       float direction, std::int32_t sides,
                                       std::int32_t mode, std::int32_t argument); // slot 34
    virtual std::int32_t cancel_segments(std::uint8_t* segment_mask,
                                        std::int32_t segment_count); // slot 38
    virtual std::int32_t cancel_ellipse(const Vector3& center, float axis_x,
                                      float axis_y, float direction,
                                      std::int32_t mode, std::int32_t argument); // slot 3C
    virtual std::int32_t cancel_star(const Vector3& center, float radius_a,
                                   float radius_b, float direction, std::int32_t sides,
                                   std::int32_t mode, std::int32_t argument); // slot 40
    virtual std::int32_t erase(std::int32_t, std::int32_t); // slot 44
    virtual std::int32_t proximity(const Vector3&, float); // slot 48
    virtual std::int32_t check_player_collision(std::int32_t mode); // slot 4C
    void set_angle(float value);
    void set_speed(float value);
    void set_field_7c(float value);
    void set_parameter_vector_704(const Vector3& value);
    void set_parameter_field_714(float value);
    void set_handle(std::uint32_t value);
    virtual std::int32_t slot_50();
    virtual std::int32_t advance_command1();      // slot 54; base returns 0
    virtual std::int32_t advance_command10();     // slot 58; base returns 0
    virtual std::int32_t advance_command2();      // slot 5C; base returns 0
    virtual std::int32_t advance_command3();      // slot 60; base returns 0
    virtual std::int32_t slot_64();
    virtual std::int32_t slot_68();
    virtual std::int32_t slot_6c();
    virtual std::int32_t slot_70();
    virtual std::int32_t slot_74();
    virtual std::int32_t slot_78();
    virtual std::int32_t slot_7c();
    virtual Laser* clone();
    virtual ~Laser();                                     // slot 84

    std::uint32_t field_04;
    IntrusiveLink<Laser> link;                            // +08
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
    std::uint32_t field_24;
    Timer age;
    Timer timer_38, timer_48;
    Vector3 position, velocity;
    float angle, field_74, speed, field_7c, field_80;
    union { std::uint32_t field_84; float field_84_real; };
    union { std::uint32_t field_88; float field_88_real; };
    std::uint32_t handle;
    LaserExtendedCommands commands;
    std::uint32_t command_index, field_694;
    union {
        std::uint64_t active_commands;
        struct { std::uint32_t low, high; } active_command_words;
        struct {
            std::uint32_t low;
            std::uint32_t bit_32 : 1;
            std::uint32_t bit_33 : 1;
            std::uint32_t upper_30 : 30;
        } active_command_fields;
    };
    // The native constructor clears this two-word record together.
    union {
        struct { std::uint32_t field_6a0, field_6a4; };
        struct { std::uint32_t low, high; } field_6a0_words;
    };
    std::uint32_t field_6a8;
    Timer timer_6ac, timer_6bc;
    std::uint32_t field_6cc, field_6d0, field_6d4;
    LaserRuntimeState* runtime_state_6d8;
    std::uint32_t field_6dc, field_6e0;
    std::int32_t field_6e4; // signed laser-family discriminator (+0x6E4)
    std::uint32_t field_6e8;
    std::int32_t view_index;
    Context* context;
    std::uint32_t field_6f4;
};
#if defined(_M_IX86)
#pragma pack(pop)
#endif

#if defined(_M_IX86)
static_assert(sizeof(Laser) == 0x6f8);
static_assert(offsetof(Laser, link) == 0x08);
static_assert(offsetof(Laser, age) == 0x28);
static_assert(offsetof(Laser, position) == 0x58);
static_assert(offsetof(Laser, velocity) == 0x64);
static_assert(offsetof(Laser, commands) == 0x90);
static_assert(offsetof(Laser, command_index) == 0x690);
static_assert(offsetof(Laser, active_commands) == 0x698);
static_assert(offsetof(Laser, timer_6ac) == 0x6ac);
static_assert(offsetof(Laser, field_6cc) == 0x6cc);
static_assert(offsetof(Laser, runtime_state_6d8) == 0x6d8);
static_assert(offsetof(Laser, field_6e4) == 0x6e4);
static_assert(offsetof(Laser, field_6e8) == 0x6e8);
static_assert(offsetof(Laser, context) == 0x6f0);
static_assert(offsetof(Laser, field_6f4) == 0x6f4);
#endif

} // namespace th20
