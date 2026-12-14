#pragma once
#include "Animation.hpp"
#include "TaskInfo.hpp"
#include "Interpolation.hpp"
#include "Timer.hpp"
#include "Viewport.hpp"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace th20 {
class AnimationFile;
class RenderMesh;
struct Graphics;
class StageResourceOwner;

// The instruction stream is variable length: time/opcode/size form the
// native eight-byte instruction header and argument zero follows at +0x08.
// The selector and the 8.5KB VM both consume the same signed size field.
struct StageResourceFileHeader {
    std::int16_t object_count;
    std::int16_t animation_count;
    std::uint32_t instance_offset;
    std::uint32_t script_offset;
    std::uint32_t field_0c;
    char animation_name[128];
};
static_assert(sizeof(StageResourceFileHeader) == 0x90);
static_assert(offsetof(StageResourceFileHeader, animation_count) == 0x02);
static_assert(offsetof(StageResourceFileHeader, instance_offset) == 0x04);
static_assert(offsetof(StageResourceFileHeader, animation_name) == 0x10);

// Typed view of the native object parameter block. The update path advances
// rotation_y by rotation_y_velocity; the culler consumes the center and full
// extent vectors at object offsets +0x18 and +0x24 respectively.
struct StageResourceObjectParameters {
    std::uint32_t projected_bounds_bypass;
    float rotation_y_velocity;
    float rotation_y;
    float field_0c;
    float field_10;
    Vector3 bounds_center;
    Vector3 bounds_extent;
};
static_assert(sizeof(Vector3) == 0x0c);
static_assert(sizeof(StageResourceObjectParameters) == 0x2c);
static_assert(offsetof(StageResourceObjectParameters, projected_bounds_bypass) == 0x00);
static_assert(offsetof(StageResourceObjectParameters, rotation_y_velocity) == 0x04);
static_assert(offsetof(StageResourceObjectParameters, rotation_y) == 0x08);
static_assert(offsetof(StageResourceObjectParameters, bounds_center) == 0x14);
static_assert(offsetof(StageResourceObjectParameters, bounds_extent) == 0x20);

// Native resource object and its variable-length primitive table. Object
// records are 0x30 bytes; primitive records begin immediately after the object
// and advance by their signed byte-size field until a negative type sentinel.
struct StageResourceObjectRecord {
    static constexpr std::int8_t has_active_animations_mask = 0x01;
    static constexpr std::int8_t passed_viewport_cull_mask = 0x02;

    std::uint16_t identifier;
    std::int8_t layer;
    std::int8_t flags;
    StageResourceObjectParameters parameters;

    // Original 0x473B20 object-space distance and projected-bounds culler.
    std::int32_t is_outside_viewport(const Vector3& instance_offset,
                                     float max_distance_squared,
                                     const ViewportState& viewport) const;
};
static_assert(sizeof(StageResourceObjectRecord) == 0x30);
static_assert(offsetof(StageResourceObjectRecord, layer) == 0x02);
static_assert(offsetof(StageResourceObjectRecord, flags) == 0x03);
static_assert(offsetof(StageResourceObjectRecord, parameters) == 0x04);

// A serialized object-table slot changes representation exactly once during
// loading: file_offset is active after the resource copy, then the loader's
// assignment starts the object pointer member lifetime. Later passes use object.
struct StageResourceObjectFileOffset {
    std::uint32_t value;
};
static_assert(sizeof(StageResourceObjectFileOffset) == sizeof(std::uint32_t));
static_assert(alignof(StageResourceObjectFileOffset) == alignof(std::uint32_t));
static_assert(offsetof(StageResourceObjectFileOffset, value) == 0x00);
static_assert(std::is_aggregate_v<StageResourceObjectFileOffset>);
static_assert(std::is_trivially_copyable_v<StageResourceObjectFileOffset>);

union StageResourceObjectTableEntry {
    StageResourceObjectFileOffset file_offset;
    StageResourceObjectRecord* object;
};
static_assert(sizeof(StageResourceObjectRecord*) == sizeof(StageResourceObjectFileOffset));
static_assert(alignof(StageResourceObjectRecord*) == alignof(StageResourceObjectFileOffset));
static_assert(sizeof(StageResourceObjectTableEntry) == sizeof(StageResourceObjectFileOffset));
static_assert(alignof(StageResourceObjectTableEntry) == alignof(StageResourceObjectFileOffset));
static_assert(offsetof(StageResourceObjectTableEntry, file_offset) == 0x00);
static_assert(offsetof(StageResourceObjectTableEntry, object) == 0x00);
static_assert(std::is_aggregate_v<StageResourceObjectTableEntry>);
static_assert(std::is_standard_layout_v<StageResourceObjectTableEntry>);
static_assert(std::is_trivially_destructible_v<StageResourceObjectTableEntry>);
static_assert(std::is_trivially_copyable_v<StageResourceObjectTableEntry>);

// The instance visibility bit shares its native short with retained flags.
struct StageResourceInstanceFlagBits {
    std::uint16_t visible : 1;
    std::uint16_t retained : 15;
};
static_assert(sizeof(StageResourceInstanceFlagBits) == 2);

// Per-instance object placement list. The signed object index is the
// terminating sentinel; each record is exactly two shorts plus a Vector3.
struct StageResourceInstanceRecord {
    std::int16_t object_index;
    StageResourceInstanceFlagBits visibility;
    Vector3 position;
};
static_assert(sizeof(StageResourceInstanceRecord) == 0x10);
static_assert(offsetof(StageResourceInstanceRecord, visibility) == 0x02);
static_assert(offsetof(StageResourceInstanceRecord, position) == 0x04);

// The signed fixed underlying type also represents unclassified positive
// record kinds and the negative end-of-stream sentinels.
enum StageResourcePrimitiveKind : std::int16_t {
    animation_transform = 0,
};
static_assert(sizeof(StageResourcePrimitiveKind) == sizeof(std::int16_t));
static_assert(std::is_same_v<std::underlying_type_t<StageResourcePrimitiveKind>, std::int16_t>);

struct StageResourcePrimitiveHeader {
    StageResourcePrimitiveKind type;
    std::int16_t size;
    std::int16_t script_index;
    std::int16_t animation_index;
};
static_assert(sizeof(StageResourcePrimitiveHeader) == 8);
static_assert(std::is_standard_layout_v<StageResourcePrimitiveHeader>);
static_assert(offsetof(StageResourcePrimitiveHeader, type) == 0x00);
static_assert(offsetof(StageResourcePrimitiveHeader, size) == 0x02);
static_assert(offsetof(StageResourcePrimitiveHeader, script_index) == 0x04);
static_assert(offsetof(StageResourcePrimitiveHeader, animation_index) == 0x06);

// Type-0 records extend the common eight-byte stream header. Unknown positive
// record kinds remain header-only and are advanced by their signed byte size.
// The loader copies serialized bytes into allocator storage; keeping this record
// an aggregate preserves implicit-lifetime creation for that type-0 payload.
struct StageResourcePrimitiveTransform : StageResourcePrimitiveHeader {
    Vector3 position;
    float scale_x;
    float scale_y;
};
static_assert(sizeof(StageResourcePrimitiveTransform) == 0x1c);
static_assert(alignof(StageResourcePrimitiveTransform) == alignof(Vector3));
static_assert(std::is_base_of_v<StageResourcePrimitiveHeader, StageResourcePrimitiveTransform>);
static_assert(std::is_aggregate_v<StageResourcePrimitiveTransform>);
static_assert(std::is_trivially_destructible_v<StageResourcePrimitiveTransform>);
static_assert(std::is_trivially_copyable_v<StageResourcePrimitiveTransform>);
static_assert(offsetof(StageResourcePrimitiveTransform, position) == sizeof(StageResourcePrimitiveHeader));
static_assert(offsetof(StageResourcePrimitiveTransform, scale_x) == 0x14);
static_assert(offsetof(StageResourcePrimitiveTransform, scale_y) == 0x18);

struct StageResourceRenderCounts {
    std::uint32_t visible_objects;
    std::uint32_t culled_objects;
    std::uint32_t primitive_draws;
};
static_assert(sizeof(StageResourceRenderCounts) == 0x0c);
static_assert(offsetof(StageResourceRenderCounts, visible_objects) == 0x00);
static_assert(offsetof(StageResourceRenderCounts, culled_objects) == 0x04);
static_assert(offsetof(StageResourceRenderCounts, primitive_draws) == 0x08);

// Serialized instruction prefix; the following argument words belong to the
// particular opcode, not to an array contained in the common header.
struct StageResourceInstructionHeader {
    std::int32_t time;
    std::int16_t opcode;
    std::int16_t size;
};
static_assert(sizeof(StageResourceInstructionHeader) == 8);
static_assert(offsetof(StageResourceInstructionHeader, time) == 0);
static_assert(offsetof(StageResourceInstructionHeader, opcode) == 4);
static_assert(offsetof(StageResourceInstructionHeader, size) == 6);

// Each opcode determines the number of operand words it consumes.
// Model that extent rather than indexing beyond a one-element array.
// Each four-byte operand independently carries an integer, a real value or
// four byte lanes (for example, packed fog color).
union StageResourceOperand {
    std::int32_t integer;
    float real;
    std::uint8_t bytes[4];
};
static_assert(sizeof(StageResourceOperand) == 4);
static_assert(alignof(StageResourceOperand) == alignof(std::int32_t));
static_assert(std::is_trivially_copyable_v<StageResourceOperand>);

template<std::size_t WordCount>
struct StageResourceInstruction : StageResourceInstructionHeader {
    StageResourceOperand operands[WordCount];
};
static_assert(sizeof(StageResourceInstruction<1>) == 12);
static_assert(sizeof(StageResourceInstruction<2>) == 16);
static_assert(sizeof(StageResourceInstruction<3>) == 20);
static_assert(sizeof(StageResourceInstruction<5>) == 28);
static_assert(sizeof(StageResourceInstruction<11>) == 52);
static_assert(offsetof(StageResourceInstruction<1>, operands) == 8);

// Inline animation layers, cull distance and the two owned mesh slots.
struct StageBackgroundScriptScalars {
    std::uint32_t inline_animation_layers[8];
    float cull_distance_squared;
    RenderMesh* meshes[2];
    float mesh_half_height[2];
    float mesh_half_width[2];
    std::uint32_t mesh_color[2];
};
static_assert(sizeof(StageBackgroundScriptScalars) == 0x44);
static_assert(offsetof(StageBackgroundScriptScalars, cull_distance_squared) == 0x20);
static_assert(offsetof(StageBackgroundScriptScalars, meshes) == 0x24);

// Native ScriptState is the 0x3310-byte subobject at Background+0x10.
// Its historical class/type spelling is still unresolved; this view names
// only fields independently anchored by the original VM and Fog routines.
struct StageOverlayColor {
    std::uint32_t packed;
    StageOverlayColor() noexcept;
};

struct StageBackgroundFogOwner {
    StageBackgroundFogOwner() noexcept;
    ~StageBackgroundFogOwner() noexcept;
    Timer timer;
    std::uint32_t instruction_offset;
    std::uint8_t camera_motion;
    std::byte unknown_015[3];
    Timer motion_timer;
    Timer secondary_motion_timer;
    VectorInterpolation direction_interpolation;
    VectorInterpolation position_interpolation;
    VectorInterpolation up_interpolation;
    FogInterpolation fog_interpolation;
    FloatInterpolation fov_interpolation;
    ViewportState camera;
    StageResourceOwner* owner;
    Animation animations[8];
    StageBackgroundScriptScalars scalars;
    Timer mesh_timers[2];
    Angle mesh_phase_x[2];
    Angle mesh_phase_y[2];
    std::uint32_t mesh_mode;
    union {
        std::uint32_t overlay_color;
        StageOverlayColor overlay;
        struct {
            std::uint8_t blue, green, red, alpha;
        } overlay_channels;
    };

    void set_fog(std::int32_t duration, std::int32_t mode,
                 const FogValue& target);
    std::int32_t __fastcall execute_script();
    void __fastcall update_meshes();
    void draw_inline_animations_for_layer(std::int32_t layer);
};
using StageBackgroundScriptState = StageBackgroundFogOwner;

// Process Background owner at 0x005C069C. The first subobject is the complete
// VM state; the trailing fields are anchored by native resource/animation,
// update, fade and frame-count consumers. Original class name remains open.
struct StageResourceFlags {
    std::uint32_t active : 1;
    std::uint32_t hide_on_fade : 1;
    std::uint32_t fading : 1;
    std::uint32_t hidden : 1;
    std::uint32_t primary_rotation : 1;
    std::uint32_t reserved_flags_high : 27;
    StageResourceFlags() noexcept;
};
static_assert(sizeof(StageResourceFlags) == sizeof(std::uint32_t));
static_assert(std::is_trivially_copyable_v<StageResourceFlags>);

class StageResourceOwner : public TaskInfo {
public:
    StageResourceOwner() noexcept;
    ~StageResourceOwner() override;
    void enable() override;
    StageBackgroundScriptState script_state;
    Animation* primitive_animations;
    StageResourceFileHeader* file;
    StageResourceObjectTableEntry* objects;
    StageResourceInstanceRecord* instances;
    const StageResourceInstructionHeader* instructions;
    AnimationFile* animation_file_value;
    StageResourceRenderCounts render_counts;
    StageResourceFlags state_flags;
    Timer fade_timer;
    std::int32_t stage_id;
    std::uint32_t frame_count;
    std::uint8_t* original_data;
    std::int32_t data_size;
    FunctionChainNode* additional_draw;

    AnimationFile* animation_file();
    std::uint32_t flag_3_value() const;
    void begin_fade_out();
    void begin_fade_in();
    void select_record(std::int32_t identifier);
    void set_fog(std::int32_t duration, std::int32_t mode,
                 const FogValue& target);
    void interrupt_animations(std::int32_t event);
    void set_primary_rotation_flag(std::uint32_t value);
    std::int32_t __fastcall update_objects();
    std::int32_t __fastcall update();
    std::int32_t draw_objects_for_layer(std::int32_t layer);
    std::int32_t draw_background_early();
    std::int32_t initialize_background(const char* filename, std::int32_t index);
    std::int32_t load_background(const char* filename);
    std::int32_t load_background_file(const char* filename);
    std::int32_t draw_background_late();
};

extern StageResourceOwner* process_stage_resource;

static_assert(offsetof(StageBackgroundScriptState, timer) == 0x000);
static_assert(offsetof(StageBackgroundScriptState, instruction_offset) == 0x010);
static_assert(offsetof(StageBackgroundScriptState, camera_motion) == 0x014);
static_assert(offsetof(StageBackgroundScriptState, motion_timer) == 0x018);
static_assert(offsetof(StageBackgroundScriptState, secondary_motion_timer) == 0x028);
static_assert(offsetof(StageBackgroundScriptState, direction_interpolation) == 0x038);
static_assert(offsetof(StageBackgroundScriptState, position_interpolation) == 0x08c);
static_assert(offsetof(StageBackgroundScriptState, up_interpolation) == 0x0e0);
static_assert(offsetof(StageBackgroundScriptState, fog_interpolation) == 0x134);
static_assert(offsetof(StageBackgroundScriptState, fov_interpolation) == 0x1d8);
static_assert(offsetof(StageBackgroundScriptState, camera) == 0x204);
static_assert(offsetof(StageBackgroundScriptState, owner) == 0x370);
#if defined(_M_IX86)
static_assert(offsetof(StageBackgroundScriptState, animations) == 0x374);
static_assert(offsetof(StageBackgroundScriptState, scalars) == 0x3294);
static_assert(offsetof(StageBackgroundScriptState, scalars) +
              offsetof(StageBackgroundScriptScalars, cull_distance_squared) ==
              0x32b4);
static_assert(offsetof(StageBackgroundScriptState, mesh_timers) == 0x32d8);
static_assert(offsetof(StageBackgroundScriptState, mesh_phase_x) == 0x32f8);
static_assert(offsetof(StageBackgroundScriptState, mesh_phase_y) == 0x3300);
static_assert(offsetof(StageBackgroundScriptState, mesh_mode) == 0x3308);
static_assert(offsetof(StageBackgroundScriptState, overlay_color) == 0x330c);
static_assert(sizeof(StageBackgroundScriptState) == 0x3310);
static_assert(offsetof(StageResourceOwner, script_state) == 0x010);
static_assert(offsetof(StageResourceOwner, primitive_animations) == 0x3320);
static_assert(offsetof(StageResourceOwner, file) == 0x3324);
static_assert(offsetof(StageResourceOwner, objects) == 0x3328);
static_assert(offsetof(StageResourceOwner, instances) == 0x332c);
static_assert(offsetof(StageResourceOwner, instructions) == 0x3330);
static_assert(offsetof(StageResourceOwner, animation_file_value) == 0x3334);
static_assert(offsetof(StageResourceOwner, render_counts) == 0x3338);
static_assert(offsetof(StageResourceOwner, state_flags) == 0x3344);
static_assert(offsetof(StageResourceOwner, fade_timer) == 0x3348);
static_assert(offsetof(StageResourceOwner, stage_id) == 0x3358);
static_assert(offsetof(StageResourceOwner, frame_count) == 0x335c);
static_assert(offsetof(StageResourceOwner, original_data) == 0x3360);
static_assert(offsetof(StageResourceOwner, data_size) == 0x3364);
static_assert(offsetof(StageResourceOwner, additional_draw) == 0x3368);
static_assert(sizeof(StageResourceOwner) == 0x336c);
#endif
}
