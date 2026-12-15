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
    std::uint8_t blend_mode;
};
static_assert(sizeof(AnimationFlagBytes) == 2);
static_assert(offsetof(AnimationFlagBytes, animation_mode) == 0);
static_assert(offsetof(AnimationFlagBytes, blend_mode) == 1);
// Mixed flag storage observed through byte/word producers and consumers.
// Offset labels preserve unresolved roles; no packing or explicit padding.
// Native renderer reads bits 4..5 together; their mode meaning is unresolved.
struct AnimationModeBits {
    std::uint8_t mode : 2;
    std::uint8_t filter_mode : 2;
    std::uint8_t texture_combine_mode : 2;
    std::uint8_t flip_bits : 2;
};
struct AnimationWord04Bits {
    std::uint32_t enabled_and_dirty_bits : 4;
    std::uint32_t depth_write_disabled : 1;
    std::uint32_t inherit_root_rotation : 1;
    std::uint32_t position_writes_offset : 1;
    std::uint32_t unread_script_toggle : 1;
    std::uint32_t ignore_game_speed : 1;
    std::uint32_t random_mode : 1;
    std::uint32_t text_outline_disabled : 1;
    std::uint32_t continuous_screen_uv : 1;
    std::uint32_t detached_from_root : 1;
    std::uint32_t unused_and_secondary_list_bits : 6;
    std::uint32_t motion_enabled : 1;
    std::uint32_t camera_fade_enabled : 1;
    std::uint32_t strip_offset_applied : 1;
    std::uint32_t inherit_root_scale : 1;
    std::uint32_t scale_mode_explicit : 1;
    std::uint32_t inherit_parent_color : 1;
    std::uint32_t update_lock_bits : 7;
};
static_assert(sizeof(AnimationWord04Bits) == 4);
struct AnimationFlagByte02 {
    // Raw byte alias preserves the native flag-byte operations while keeping
    // the independently observed bit names available to other owners.
    union {
        std::uint8_t raw;
        struct { std::uint8_t visible : 1; std::uint8_t unused_bits : 7; };
    };
};
struct AnimationFlagByte09 {
    union {
        std::uint8_t raw;
        struct {
            std::uint8_t wait_and_camera_bits : 2;
            std::uint8_t color_mode : 3;
            std::uint8_t address_mode_v : 2;
            std::uint8_t unused_top_bit : 1;
        };
        struct {
            std::uint8_t waiting_for_interrupt : 1;
            std::uint8_t follow_stage_camera : 1;
            std::uint8_t color_mode_bits : 3;
            std::uint8_t address_v_and_top_bits : 3;
        };
    };
};
struct AnimationFlagByte0B {
    union {
        std::uint8_t raw;
        struct {
            std::uint8_t viewport_placement_mode : 2;
            std::uint8_t unused_bits : 6;
        };
    };
};
static_assert(sizeof(AnimationFlagByte02) == 1);
static_assert(sizeof(AnimationFlagByte09) == 1);
static_assert(sizeof(AnimationFlagByte0B) == 1);
struct AnimationFlags {
    union { std::uint16_t mode_word; AnimationFlagBytes modes; };
    union { std::uint8_t visibility_flags; AnimationFlagByte02 visibility_bits; };
    std::uint8_t unused_byte_after_visibility;
    union { std::uint32_t state_flags; AnimationWord04Bits state_bits; };
    union {
        std::uint8_t render_flags;
        AnimationModeBits render_bits;
    };
    union { std::uint8_t script_flags; AnimationFlagByte09 script_bits; };
    // Native SprtInf+0x4A2 high three bits are read as a true byte bitfield
    // by the entire BulletInf single draw-group loop. Keep the exact
    // original one-byte raw alias for existing consumers.
    union {
        std::uint8_t orientation_flags;
        struct { std::uint8_t address_mode_u : 2; std::uint8_t rotation_order : 3; std::uint8_t auto_rotate_mode : 3; } orientation_bits;
    };
    // Selects the screen/viewport placement path; values 1 and 2 choose
    // distinct WindowState origin pairs, while zero stays mesh-relative.
    union { std::uint8_t placement_flags; AnimationFlagByte0B placement_bits; };
    // The byte selects how animation geometry is scaled against the window.
    std::uint8_t scale_mode : 8;
    std::uint8_t unused_byte_after_scale_mode, unused_second_byte_after_scale_mode, unused_third_byte_after_scale_mode;
    // Horizontal/vertical corner anchors are independent 32-bit script words.
    std::uint32_t horizontal_anchor, vertical_anchor;
    union {
        std::uint32_t lifetime_flags;
        struct {
            std::uint8_t unused_low_bit : 1;
            std::uint8_t keep_on_file_detach : 1;
            std::uint8_t unused_bits : 6;
        } lifetime_bits;
    };
    std::uint32_t suspend_flags;
};
static_assert(sizeof(AnimationFlags) == 0x20);
static_assert(offsetof(AnimationFlags, visibility_flags) == 2);
static_assert(offsetof(AnimationFlags, script_flags) == 9);
static_assert(offsetof(AnimationFlags, orientation_flags) == 10);
static_assert(offsetof(AnimationFlags, placement_flags) == 11);
static_assert(offsetof(AnimationFlags, horizontal_anchor) == 0x10);
static_assert(offsetof(AnimationFlags, vertical_anchor) == 0x14);
// Native immutable identity value at 0056E068; production data definition
// and its original global initialization contract remain pending.
extern const Matrix4 identity_matrix;
// Native nested constructors establish every value owner and its stride.
struct AnimationBase {
    Timer timer;
    std::int32_t interrupt_return_offset, layer, script_file_id, sprite_file_id, sprite_index, script_index, instruction_offset;
    FVector position, rotation, rotation_speed;
    Vector2 scale, secondary_scale, scale_speed, uv_scale, sprite_size;
    float texture_offset_u, texture_offset_v;
    FVector anchor_offset;
    VectorInterpolation position_interpolation;
    IntegerTripleInterpolation color_interpolation;
    IntegerInterpolation alpha_interpolation;
    VectorInterpolation rotation_interpolation;
    AngleInterpolation rotation_z_interpolation;
    Vector2Interpolation scale_interpolation, secondary_scale_interpolation, uv_scale_interpolation;
    IntegerTripleInterpolation secondary_color_interpolation;
    IntegerInterpolation secondary_alpha_interpolation;
    FloatInterpolation u_scroll_speed_interpolation, v_scroll_speed_interpolation;
    Vector2 uv_corners[4], uv_size;
    float u_scroll_speed, v_scroll_speed;
    std::int32_t source_left, source_top, source_right, source_bottom;
    Matrix4 size_matrix, texture_matrix;
    std::int32_t pending_interrupt, sprite_change_time;
    std::uint16_t script_id;
    AnmVariables variables;
    FVector position_offset;
    union { std::uint32_t color; AnimationColorChannels color_channels; };
    union { std::uint32_t secondary_color; AnimationColorChannels secondary_color_channels; };
    AnimationFlags flags;
    float camera_fade_start, camera_fade_end;
    AnimationBase() noexcept;
};
static_assert(offsetof(AnimationBase, timer) == 0);
static_assert(offsetof(AnimationBase, flags) + offsetof(AnimationFlags, visibility_flags) == 0x49a);
class SprtInf {
public:
    AnimationBase base;
    SprtID handle;
    std::uint32_t index;
    Timer script_time, age;
    std::uint32_t renderer_group;
    IntrusiveLink<SprtInf> renderer_link, staging_link;
    AnimationChildLinks child_links;
    IntrusiveLink<SprtInf> retirement_link;
    // These two observed words remain semantically unresolved.
    std::uint32_t release_guard, unread_cleared_word;
    SprtInf* root;
    SprtInf* parent;
    float local_slowdown;
    void* geometry;
    SprtFuncBaseInf* callback;
    std::uint32_t geometry_bytes;
    // Lifecycle state used by the renderer/retirement pipeline.
    std::uint32_t retirement_state;
    std::uint32_t spawn_flags;
    std::uint8_t unread_text_setting, unread_text_setting_pair;
    Matrix4 transform_matrix;
    FVector entity_position;
    // Native callers publish different callback-owner pointers at +5C8.
    void* user_data;
    std::uint32_t effective_color;
    FVector accumulated_rotation;
    AnimationEntryCallback update_callback;
    AnimationScriptCallback sprite_remap_callback;
    SprtInf() noexcept;
    ~SprtInf() noexcept;
    // Nonzero release_guard enters the native repeated-handle-clear loop.
    void release_resources();
    void* allocate_geometry(std::int32_t bytes);
    AnmVariables& variables();
    SprtInf* find_child(std::int32_t identifier, std::int32_t ordinal);
    void clear_flag0_recursively();
    void set_flag0_recursively();
    void resume_recursively();
    void suspend_recursively();
    void copy_base(const SprtInf* source);
    void clear_retirement_state();
    void clear_pending_fields();
    void set_update_callback(AnimationEntryCallback value);
    void set_sprite_remap_callback(AnimationScriptCallback value);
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
    void hide();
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
    void set_secondary_scale(float x, float y);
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
    void set_secondary_alpha(std::uint8_t alpha);
    void interpolate_secondary_alpha_to(std::int32_t duration, std::int32_t mode, std::uint8_t alpha);
    FVector& entity_position_ref();
    Vector2& scale_ref();
    void interpolate_position(std::int32_t duration, std::int32_t mode,
                              const FVector& from, const FVector& to);
    void set_layer(std::int32_t layer);
    // Writes flags.scale_mode (SprtInf +0x4A4).
    void set_scale_mode(std::uint8_t mode);
    void update_layer();
    void set_blend_mode(std::uint32_t value);
    void set_keep_on_file_detach(std::uint8_t value);
    std::uint8_t color_alpha() const;
    FVector& position_offset_ref();
    SprtGroupInf* previous_file();
    void interpolate_secondary_alpha(std::int32_t frames, std::int32_t curve,
    std::uint8_t start, std::uint8_t end);
    void interpolate_rgb(std::int32_t frames, std::int32_t curve,
    const Color3& start, const Color3& end);
    void interpolate_primary_rgb(std::int32_t frames, std::int32_t curve,
    const Color3& start, const Color3& end);
    void interpolate_secondary_scale(std::int32_t frames, std::int32_t curve,
    const Vector2& from, const Vector2& to);
    void interpolate_uv_scale(std::int32_t frames, std::int32_t curve,
    const Vector2& from, const Vector2& to);
    void interpolate_position_bezier(std::int32_t frames, const FVector& from,
    const FVector& tangent_first, const FVector& to,
    const FVector& tangent_last);
    SprtID find_child_handle(int identifier, int ordinal);
    void release_geometry();
    void set_position_through_pool(const FVector& position);
    void start_stage();
    void finish_stage();
    std::int32_t age_value() const;
    std::int32_t script_id_value() const;
    std::uint32_t& color_ref();
    void set_filter_mode(std::uint8_t value);
    void fade_alpha(std::int32_t frames, std::int32_t mode,
        std::uint8_t start, std::uint8_t end);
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
static_assert(offsetof(AnimationFlags, unused_byte_after_scale_mode) == 0x0d);
static_assert(sizeof(AnimationBase) == 0x4c0);
static_assert(offsetof(AnimationBase, texture_offset_u) == 0x78);
static_assert(offsetof(AnimationBase, texture_offset_v) == 0x7c);
static_assert(offsetof(AnimationBase, variables) == 0x444);
static_assert(offsetof(AnimationBase, flags) == 0x498);
#if defined(_M_IX86)
static_assert(sizeof(SprtInf) == 0x5e4);
static_assert(offsetof(SprtInf, renderer_link) == 0x4ec);
static_assert(sizeof(AnimationChildLinks) == 0x28);
static_assert(offsetof(SprtInf, child_links) == 0x514);
static_assert(offsetof(SprtInf, retirement_link) == 0x53c);
static_assert(offsetof(SprtInf, transform_matrix) == 0x57c);
static_assert(sizeof(PooledAnimation) == 0x600);
static_assert(offsetof(PooledAnimation, active) == 0x5f8);
static_assert(sizeof(AnimationPool) == 0x6000000);
static_assert(offsetof(AnimationPool, records) == 0);
#endif
}
