#pragma once
#include "Timer.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Matrix4.hpp"
#include "Interpolation.hpp"
#include "AnmVariables.hpp"
#include "AnimationHandle.hpp"
#include "IntrusiveLink.hpp"
#include "Color3.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
class SprtInf;
struct SprtDataInf;
class SprtGroupInf;
// Native indices 0/1 select the sibling node and child sentinel. The separate
// +53C publication node is independently initialized and appended.
struct AnimationChildLinks {
    IntrusiveLink<SprtInf> nodes[2];
    IntrusiveLink<SprtInf>& operator[](std::int32_t index);
};
class SprtFuncBaseInf;
// Native x86 default __cdecl calls return signed32 and clean 4/8 caller bytes.
using AnimationEntryCallback = std::int32_t (*)(SprtInf*);
using AnimationScriptCallback = std::int32_t (*)(SprtInf*, std::int32_t);
struct sprtVERTEXC;
struct AnimationColorChannels { std::uint8_t blue, green, red, alpha; };
struct AnimationFlagBytes {
    std::uint8_t animation_mode;
    std::uint8_t flag_byte_01;
};
static_assert(sizeof(AnimationFlagBytes) == 2);
static_assert(offsetof(AnimationFlagBytes, animation_mode) == 0);
static_assert(offsetof(AnimationFlagBytes, flag_byte_01) == 1);
// Mixed flag storage observed through byte/word producers and consumers.
// Offset labels preserve unresolved roles; no packing or explicit padding.
// Native renderer reads bits 4..5 together; their mode meaning is unresolved.
struct AnimationModeBits {
    std::uint8_t mode : 2;
    std::uint8_t other_2_3 : 2;
    std::uint8_t field_4_5 : 2;
    std::uint8_t other_6_7 : 2;
};
struct AnimationWord04Bits {
    std::uint32_t other_00_03 : 4;
    std::uint32_t depth_write_disabled : 1;
    std::uint32_t bit_5 : 1;
    std::uint32_t bit_6 : 1;
    std::uint32_t bit_7 : 1;
    std::uint32_t bit_8 : 1;
    std::uint32_t bit_9 : 1;
    std::uint32_t bit_10 : 1;
    std::uint32_t bit_11 : 1;
    std::uint32_t bit_12 : 1;
    std::uint32_t other_13_18 : 6;
    std::uint32_t bit_19 : 1;
    std::uint32_t bit_20 : 1;
    std::uint32_t bit_21 : 1;
    std::uint32_t bit_22 : 1;
    std::uint32_t bit_23 : 1;
    std::uint32_t bit_24 : 1;
    std::uint32_t high : 7;
};
static_assert(sizeof(AnimationWord04Bits) == 4);
struct AnimationFlagByte02 {
    // Raw byte alias preserves the native flag-byte operations while keeping
    // the independently observed bit names available to other owners.
    union {
        std::uint8_t byte_02;
        struct { std::uint8_t bit_10 : 1; std::uint8_t other_02 : 7; };
    };
};
struct AnimationFlagByte09 {
    union {
        std::uint8_t byte_09;
        struct {
            std::uint8_t other_09_low : 2;
            std::uint8_t color_mode : 3;
            std::uint8_t other_09_5_6 : 2;
            std::uint8_t other_09_bit_7 : 1;
        };
        struct {
            std::uint8_t bit_0 : 1;
            std::uint8_t other_09_bit_1 : 1;
            std::uint8_t color_mode_bits : 3;
            std::uint8_t other_09_high_bits : 3;
        };
    };
};
struct AnimationFlagByte0B {
    union {
        std::uint8_t byte_0b;
        struct {
            std::uint8_t viewport_placement_mode : 2;
            std::uint8_t other_0b : 6;
        };
    };
};
static_assert(sizeof(AnimationFlagByte02) == 1);
static_assert(sizeof(AnimationFlagByte09) == 1);
static_assert(sizeof(AnimationFlagByte0B) == 1);
struct AnimationFlags {
    union { std::uint16_t field_00; AnimationFlagBytes bytes_00; };
    union { std::uint8_t byte_02; AnimationFlagByte02 bits_02; };
    std::uint8_t field_03;
    union { std::uint32_t word_04; AnimationWord04Bits bits_04; };
    union {
        std::uint8_t byte_08;
        AnimationModeBits bits_08;
    };
    union { std::uint8_t byte_09; AnimationFlagByte09 bits_09; };
    // Native SprtInf+0x4A2 high three bits are read as a true byte bitfield
    // by the entire BulletInf single draw-group loop. Keep the exact
    // original one-byte raw alias for existing consumers.
    union {
        std::uint8_t field_0a;
        struct { std::uint8_t low_2 : 2; std::uint8_t middle_3 : 3; std::uint8_t upper_3 : 3; } bits_0a;
    };
    // Selects the screen/viewport placement path; values 1 and 2 choose
    // distinct WindowState origin pairs, while zero stays mesh-relative.
    union { std::uint8_t byte_0b; AnimationFlagByte0B bits_0b; };
    // The byte selects how animation geometry is scaled against the window.
    union {
        std::uint8_t field_0c : 8;
        std::uint8_t scale_mode : 8;
    };
    std::uint8_t field_0d, field_0e, field_0f;
    // Horizontal/vertical corner anchors are independent 32-bit script words.
    // The word_* aliases preserve raw-layout users while semantic consumers
    // use the recovered names from the native corner and triangle paths.
    union { std::uint32_t horizontal_anchor; std::uint32_t word_10; };
    union { std::uint32_t vertical_anchor; std::uint32_t word_14; };
    union {
        std::uint32_t word_18;
        struct {
            std::uint8_t first : 1;
            std::uint8_t bit_1 : 1;
            std::uint8_t rest : 6;
        } bits_18;
    };
    std::uint32_t word_1c;
};
static_assert(sizeof(AnimationFlags) == 0x20);
static_assert(offsetof(AnimationFlags, byte_02) == 2);
static_assert(offsetof(AnimationFlags, byte_09) == 9);
static_assert(offsetof(AnimationFlags, field_0a) == 10);
static_assert(offsetof(AnimationFlags, byte_0b) == 11);
static_assert(offsetof(AnimationFlags, horizontal_anchor) == 0x10);
static_assert(offsetof(AnimationFlags, vertical_anchor) == 0x14);
// Native immutable identity value at 0056E068; production data definition
// and its original global initialization contract remain pending.
extern const Matrix4 identity_matrix;
// Native nested constructors establish every value owner and its stride.
struct AnimationBase {
    Timer timer;
    std::int32_t field_10, field_14, field_18, field_1c, field_20, field_24, field_28;
    FVector vector_2c, vector_38, vector_44;
    Vector2 vector_50, vector_58, vector_60, vector_68, vector_70;
    union {
        float field_78;
        float texture_offset_u;
    };
    union {
        float field_7c;
        float texture_offset_v;
    };
    FVector vector_80;
    VectorInterpolation interpolation_8c;
    IntegerTripleInterpolation interpolation_e0;
    IntegerInterpolation interpolation_134;
    VectorInterpolation interpolation_160;
    AngleInterpolation interpolation_1b4;
    Vector2Interpolation interpolation_1e0, interpolation_220, interpolation_260;
    IntegerTripleInterpolation interpolation_2a0;
    IntegerInterpolation interpolation_2f4;
    FloatInterpolation interpolation_320, interpolation_34c;
    Vector2 vectors_378[4], vector_398;
    float field_3a0, field_3a4;
    std::int32_t field_3a8, field_3ac, field_3b0, field_3b4;
    Matrix4 matrix_3b8, matrix_3f8;
    std::int32_t field_438, field_43c;
    std::uint16_t field_440;
    AnmVariables variables;
    FVector vector_484;
    union { std::uint32_t color_490; AnimationColorChannels channels_490; };
    union { std::uint32_t color_494; AnimationColorChannels channels_494; };
    AnimationFlags flags;
    float field_4b8, field_4bc;
    AnimationBase() noexcept;
};
static_assert(offsetof(AnimationBase, timer) == 0);
static_assert(offsetof(AnimationBase, flags) + offsetof(AnimationFlags, byte_02) == 0x49a);
class SprtInf {
public:
    AnimationBase base;
    SprtID handle;
    std::uint32_t index;
    Timer timer_4c8, timer_4d8;
    std::uint32_t field_4e8;
    IntrusiveLink<SprtInf> link_4ec, link_500;
    AnimationChildLinks child_links;
    IntrusiveLink<SprtInf> link_53c;
    // These two observed words remain semantically unresolved.
    std::uint32_t field_550, field_554;
    SprtInf* parent_558;
    SprtInf* parent_55c;
    float field_560;
    void* geometry;
    SprtFuncBaseInf* callback;
    std::uint32_t geometry_bytes;
    // Lifecycle view used by the renderer/retirement pipeline. Keep the
    // original field_570 spelling for the already-exact clear_field_570 ABI.
    union {
        std::uint32_t field_570;
        std::uint32_t retirement_state;
    };
    std::uint32_t field_574;
    std::uint8_t field_578, field_579;
    Matrix4 matrix_57c;
    FVector vector_5bc;
    // Native callers publish different callback-owner pointers at +5C8.
    void* user_data;
    std::uint32_t field_5cc;
    FVector vector_5d0;
    AnimationEntryCallback field_5dc;
    AnimationScriptCallback field_5e0;
    SprtInf() noexcept;
    ~SprtInf() noexcept;
    // Nonzero field_550 enters the native repeated-handle-clear loop.
    void release_resources();
    void* allocate_geometry(std::int32_t bytes);
    AnmVariables& variables();
    SprtInf* find_child(std::int32_t identifier, std::int32_t ordinal);
    void clear_flag0_recursively();
    void set_flag0_recursively();
    void clear_flag_4b4_recursively();
    void set_flag_4b4_recursively();
    void copy_base(const SprtInf* source);
    void clear_field_570();
    void clear_pending_fields();
    void set_field_5dc(AnimationEntryCallback value);
    void set_field_5e0(AnimationScriptCallback value);
    std::int32_t* integer_argument(std::int32_t* value, std::uint16_t mask, std::int32_t index);
    float* float_argument(float* value, std::uint16_t mask, std::int32_t index);
    std::int32_t integer_value(std::int32_t value);
    float float_value(float value);
    FVector& rotation_sum();
    FVector& transform_direction(FVector& value, std::int32_t rotate, std::int32_t scale);
    SprtFuncBaseInf* set_callback(SprtFuncBaseInf* value);
    void interrupt(std::int32_t event);
    void interrupt_offset_7(std::int32_t event);
    std::int32_t update();
    std::int32_t submit_draw();
    float texture_v(std::int32_t corner);
    bool is_active() const;
    void clear_flag_02();
    FVector& position(FVector& output);
    // Recursive raw world-position composition used by VM child spawning.
    FVector& world_position_for_spawn(FVector& output);
    FVector& raw_world_position(FVector& output);
    FVector& transform_raw_position(FVector& value);
    FVector& transform_position(FVector& value);
    float rotation_z_value();
    float scale_x_value();
    float scale_y_value();
    void update_geometry();
    // Native 0x445770 SprtInf corner-mode projection dispatch.
    void project_corners(FVector* corners);
    void update_motion();
    void update_interpolations();
    float slowdown();
    void reset();
    void set_slowdown(float value);
    void stop();
    void set_position(const FVector& position);
    void set_position_x(float x);
    void set_position_y(float y);
    void activate_display(std::int32_t value);
    void set_collision_color_mode(std::uint8_t value);
    void set_base_position(const FVector& value);
    void set_base_position_x(float x);
    void set_base_position_y(float y);
    void set_sprite_size(float width, float height);
    void set_tint_channels(std::uint8_t red, std::uint8_t green,
                           std::uint8_t blue, std::uint8_t alpha);
    sprtVERTEXC* mesh_vertices();
    FVector& position_ref();
    SprtGroupInf* animation_file();
    std::uint32_t sprite_texture_index();
    SprtDataInf* sprite_data();
    SprtDataInf* sprite_data(std::int32_t index);
    float inherited_scale_y();
    float inherited_scale_x();
    float height();
    float width();
    void set_width(float width);
    void set_beam_fraction(float value);
    void select_sprite(std::int32_t index);
    void set_rotation(float angle);
    void set_rotation_x(float angle);
    void set_rotation_x_forward(float angle);
    void set_sprite_from_previous_file(std::int32_t script);
    void set_rotation_z(float angle);
    float rotation_y_value() const;
    float base_position_y() const;
    void set_rotation_y(float angle);
    void set_rotation_y_forward(float angle);
    // ANM opcode 0x57 angular-rate vector and opcode 0x58 scale-rate pair.
    void set_rotation_speed(float x, float y, float z);
    void set_scale_speed(float x, float y);
    void set_scale(float x, float y);
    void set_anchors(std::uint32_t horizontal, std::uint32_t vertical);
    void set_texture_rectangle(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height);
    void set_scale_x(float x);
    void set_scale_y(float y);
    void set_scale_58(float x, float y);
    void interpolate_scale(std::int32_t duration, std::int32_t mode, float x, float y);
    void interpolate_scale_range(std::int32_t duration, std::int32_t mode,
                                 const Vector2& from, const Vector2& to);
    void set_packed_color(std::uint32_t color);
    void set_rgb(std::uint32_t color);
    void crop_sprite(float x, float y, float width, float height);
    void set_secondary_color(std::uint32_t color);
    void set_color(std::uint8_t red, std::uint8_t green, std::uint8_t blue);
    void interpolate_color(std::int32_t duration, std::int32_t mode, const Color3& color);
    void interpolate_color(std::int32_t duration, std::int32_t mode,
                           std::uint32_t from, std::uint32_t to);
    void set_red(std::uint8_t value);
    void set_green(std::uint8_t value);
    void set_blue(std::uint8_t value);
    void interrupt_mode1();
    void set_alpha(std::uint8_t alpha);
    void interpolate_alpha(std::int32_t duration, std::int32_t mode, std::uint8_t alpha);
    void set_alpha_494(std::uint8_t alpha);
    void interpolate_alpha_494(std::int32_t duration, std::int32_t mode, std::uint8_t alpha);
    FVector& vector_5bc_ref();
    Vector2& scale_ref();
    void interpolate_position(std::int32_t duration, std::int32_t mode,
                              const FVector& from, const FVector& to);
    void set_layer(std::int32_t layer);
    // Writes flags.scale_mode (SprtInf +0x4A4).
    void set_scale_mode(std::uint8_t mode);
    void update_layer();
    void set_flag_byte_01(std::uint32_t value);
    void set_flag_4b0_bit1(std::uint8_t value);
    std::uint8_t color_alpha_44c650() const;
    FVector& vector_484_44cb00();
    SprtGroupInf* previous_file_437470();
    void interpolate_secondary_alpha_438bd0(std::int32_t frames, std::int32_t curve,
    std::uint8_t start, std::uint8_t end);
    void interpolate_rgb_438cc0(std::int32_t frames, std::int32_t curve,
    const Color3& start, const Color3& end);
    void interpolate_primary_rgb_438d50(std::int32_t frames, std::int32_t curve,
    const Color3& start, const Color3& end);
    void interpolate_secondary_scale_438db0(std::int32_t frames, std::int32_t curve,
    const Vector2& from, const Vector2& to);
    void interpolate_uv_scale_438e30(std::int32_t frames, std::int32_t curve,
    const Vector2& from, const Vector2& to);
    void configure_45d150(std::int32_t frames, const FVector& from,
    const FVector& tangent_first, const FVector& to,
    const FVector& tangent_last);
    SprtID find_child_handle_44c830(int identifier, int ordinal);
    void release_geometry_44c5f0();
    void set_position_forward_450320(const FVector& position);
    void start_stage_4888e0();
    void finish_stage_488900();
};
// Actual pooled storage; its constructor retains the shared child contracts.
// The whole fixed-capacity owner follows the native array lifetime protocol.
struct PooledAnimation {
    SprtInf animation;
    IntrusiveLink<SprtInf> free_link;
    std::uint8_t active;
    std::uint32_t index;
    PooledAnimation();
};
struct AnimationPool {
    static constexpr std::size_t capacity = 65536;
    PooledAnimation records[capacity];
    AnimationPool() noexcept;
    ~AnimationPool() noexcept;
    PooledAnimation* begin() noexcept { return records; }
    PooledAnimation* end() noexcept { return records + capacity; }
    PooledAnimation& operator[](std::size_t index) { return records[index]; }
};
static_assert(offsetof(AnimationFlags, field_0d) == 0x0d);
static_assert(sizeof(AnimationBase) == 0x4c0);
static_assert(offsetof(AnimationBase, texture_offset_u) == 0x78);
static_assert(offsetof(AnimationBase, texture_offset_v) == 0x7c);
static_assert(offsetof(AnimationBase, variables) == 0x444);
static_assert(offsetof(AnimationBase, flags) == 0x498);
#if defined(_M_IX86)
static_assert(sizeof(SprtInf) == 0x5e4);
static_assert(offsetof(SprtInf, link_4ec) == 0x4ec);
static_assert(sizeof(AnimationChildLinks) == 0x28);
static_assert(offsetof(SprtInf, child_links) == 0x514);
static_assert(offsetof(SprtInf, link_53c) == 0x53c);
static_assert(offsetof(SprtInf, matrix_57c) == 0x57c);
static_assert(sizeof(PooledAnimation) == 0x600);
static_assert(offsetof(PooledAnimation, active) == 0x5f8);
static_assert(sizeof(AnimationPool) == 0x6000000);
static_assert(offsetof(AnimationPool, records) == 0);
#endif
}
