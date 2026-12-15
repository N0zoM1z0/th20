#pragma once
#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Worker.hpp"
#include "Matrix4.hpp"
#include "SpriteVertices.hpp"
#include "NativeRendererPoolRegister.hpp"
#include "NativeAsciiTextDrawView.hpp"
#include "EffectParameters.hpp"
#include <array>
#include <functional>
#include <string_view>
struct IDirect3DVertexBuffer9;
struct IDirect3DBaseTexture9;
struct IDirect3DTexture9;
struct IDirect3DSurface9;
struct tagRECT;

namespace th20 {
struct SprtDataInf;
struct SprtGroupTexInf;
struct Vector2;
struct EmbeddedTextureHeader;
struct NativeAnmGroupHeader;
struct NativeAnimationFileLoadView;

// One of four pending surface copies at +0x18: a rectangle of a loaded
// file texture copied into a destination rectangle at the next frame.
// file_index is -1 for a free slot. The window frame queues requests and
// SprtCtrlInf::prepare_frame_41bfc0 performs them.
struct SurfaceCaptureRequest {
    std::int32_t file_index = 0, texture_index = 0;
    std::int32_t src_left = 0, src_top = 0, src_width = 0, src_height = 0;
    std::int32_t dest_left = 0, dest_top = 0, dest_width = 0, dest_height = 0;
    SurfaceCaptureRequest() noexcept = default;
};
static_assert(sizeof(SurfaceCaptureRequest) == 0x28);

struct RendererGroup {
    IntrusiveList<SprtInf> main, secondary, staging;
    RendererGroup();
    SprtID spawn_normal_44b7f0(SprtInf* anim);
    SprtID spawn_flag2_44b840(SprtInf* anim);
    SprtID spawn_flag4_44b8e0(SprtInf* anim);
    SprtID spawn_flag6_44b890(SprtInf* anim);
    int classify_primary_44a090(int identifier);
    int classify_secondary_44a210(int identifier);
};

struct RendererGroupArray {
    RendererGroup records[1];
    RendererGroupArray() noexcept;
    RendererGroup& operator[](std::size_t index);
};
void __fastcall apply_renderer_staging_449fa0(RendererGroup* renderer);

// The original sprite manager (SprtCtrlInf, core/main.cpp:173 and
// SprtCtrlInf::getSprt(SprtID) in RTTI). It owns the SprtInf pool, the loaded
// SprtGroupInf files, the vertex staging buffers and every draw routine; the
// single instance is published through current_animation_pool.
class SprtCtrlInf {
public:
    std::uint8_t field_00 = 0;
    Worker worker_4;
    std::uint32_t field_14 = 0;
    SurfaceCaptureRequest capture_requests[4];
    std::uint32_t field_b8 = 0, field_bc = 0, field_c0 = 0, field_c4 = 0;
    float field_c8 = 0, field_cc = 0, field_d0 = 0, field_d4 = 0;
    std::uint32_t field_d8 = 0;
    SprtInf resident_dc;
    std::int32_t selected_view = 0, alternate_view = 0;
    RendererGroupArray renderers;
    AnimationPool pool;
    std::uint32_t field_6000710 = 0, field_6000714 = 0;
    IntrusiveLink<SprtInf> free_head;
    IntrusiveLink<SprtInf>* free_tail = nullptr;
    std::array<SprtGroupInf*, 42> files{};
    Matrix4 matrix;
    SprtInf resident_6000818;
    // A four-byte interval separates the resident SprtInf and the next
    // independently observed scalar. No constructor write is observed here.
    std::uint32_t field_6000dfc;
    std::uint32_t field_6000e00 = 0, field_6000e04 = 0;
    std::int32_t texture_id = 0;
    std::uint8_t field_6000e0c = 0, field_6000e0d = 0, field_6000e0e = 0;
    std::uint8_t field_6000e0f = 0, field_6000e10 = 0, field_6000e11 = 0;
    std::uint8_t field_6000e12 = 0, field_6000e13 = 0, field_6000e14 = 0;
    SprtDataInf* cached_sprite = nullptr;
    IDirect3DVertexBuffer9* corner_vertex_buffer = nullptr;
    SpriteCorner corners[4];
    std::uint32_t quad_count = 0;
    sprtVERTEXC textured_vertices[0x100000];
    sprtVERTEXC* textured_current = nullptr;
    sprtVERTEXC* textured_begin = nullptr;
    std::uint32_t field_7c00e7c = 0;
    SpriteColoredVertex colored_vertices[0x10000];
    SpriteColoredVertex* colored_current = nullptr;
    SpriteColoredVertex* colored_begin = nullptr;
    NativeGenerationPool generation;
    PackedColor draw_color;
    std::uint32_t color_override = 0;

    SprtCtrlInf() noexcept;
    void load_resources_44d020();
    std::int32_t postload_group(SprtGroupInf*, std::uint32_t, std::int32_t, std::int32_t, struct NativeAnmGroupHeader*);
    SprtGroupInf* postload_file(SprtGroupInf*);
    bool files_ready();
    SprtGroupInf* find_file(std::string_view filename);
    std::int32_t update_44dfb0();
    void release_vertex_buffer_4dab40();
    void set_draw_tint(std::uint32_t color);
    int prefer_alternate_44c8a0();
    RendererGroup* choose_renderer_44c8c0(int view);
    SprtID register_44c8f0(SprtInf* anim);
    int select_renderer_group_449e40(int identifier);
    void clear_view_selection_44ee70();
    void reset_layer_marker_4dd820();
    ~SprtCtrlInf() noexcept;

    // Pool, handle and draw entry points.
    std::int32_t release_animation(SprtInf* animation);
    void select_draw_layer(std::int32_t layer, std::int32_t view_index);
    std::int32_t draw(SprtInf* animation);
    void flush_draws();
    SprtInf* allocate_animation();
    // Runs the SprtInf VM for one animation (0x00435500).
    std::int32_t update_animation(SprtInf* animation);
    SprtGroupInf* file_by_index(std::int32_t index);
    void select_view(std::int32_t view_index);
    SprtInf* getSprt(std::uint32_t index);
    void mark_animation_tree_for_retirement(SprtInf* animation);
    void retire_handle(std::uint32_t index);
    void interrupt_handle(std::uint32_t index, std::int32_t event);
    void set_handle_rotation(std::uint32_t index, float value);
    void set_handle_position(std::uint32_t index, const FVector& position);
    void set_handle_scale(std::uint32_t index, float x, float y);
    void set_handle_scale_58(std::uint32_t index, float x, float y);
    void update_descendants_44efc0(std::uint32_t handle, std::int32_t event);
    void queue_retired_animation_44f840(SprtInf* animation, IntrusiveList<SprtInf>* pending);
    int belongs_to_pool_44d970(SprtInf* animation);
    void set_animation_position_4502f0(SprtInf* animation, const FVector& position);
    void reset_staging_buffers_445a40();

    // Device-loss and per-stage render-state resets.
    void frame_lost_41dbe0();
    void frame_restored_41d9f0();
    void restart_state_41db40();
    void restart_state_41db60();
    void restart_state_41db80();
    void restart_state_41dba0();
    void restart_state_41dbc0();
    void reset_sprite_cache_424080();
    void reset_color_cache_4240a0();
    void common_init_475170();
    void reset_draw_cache_475120();
    void invalidate_draw_owner_475150();
    void set_draw_mode_477770(std::uint8_t mode);
    void reset_after_stage_draw_4750a0();

    // Files and textures.
    SprtGroupInf* load_file(std::int32_t index, const char* filename);
    SprtGroupInf* find_or_load_file_44eb30(std::int32_t index, const char* filename);
    NativeAnimationFileLoadView* preload_anm_44ed40(std::uint32_t index, const char* filename);
    std::int32_t parse_group_44ebf0(NativeAnimationFileLoadView* file,
        std::int32_t index, const NativeAnmGroupHeader* header);
    void detach_file_44fd30(SprtGroupInf* file, char flag);
    void cleanup_texture_44c510(SprtGroupTexInf* record);
    void release_file_slot_44c430(std::int32_t index);
    void retire_file_animations(std::int32_t index, char preserve_flag1);
    void finalize_uploaded_texture_451910(IDirect3DTexture9* texture);
    std::int32_t create_embedded_texture(SprtGroupTexInf*, const EmbeddedTextureHeader*,
        std::int32_t, std::int32_t, std::int32_t);
    std::int32_t refresh_texture(SprtGroupTexInf*, const std::uint8_t*, std::uint32_t,
        std::int32_t, std::int32_t, std::int32_t);
    std::int32_t create_uploaded_texture_44e8f0(
        SprtGroupTexInf* record, std::int32_t native_format,
        std::int32_t original_parameter_10,
        std::int32_t width, std::int32_t height,
        std::int32_t left, std::int32_t top,
        std::int32_t clipped_width, std::int32_t clipped_height);

    // Surface copies queued by the window frame.
    void prepare_frame_41bfc0();
    std::int32_t queue_sprite_capture(SprtID handle, std::int32_t x, std::int32_t y,
        std::int32_t width, std::int32_t height);
    std::int32_t queue_capture(std::int32_t file, std::int32_t texture,
        std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
        std::int32_t dest_x, std::int32_t dest_y, std::int32_t dest_width, std::int32_t dest_height);
    void blit_surface_rect_44bb10(const SurfaceCaptureRequest* command);
    void blit_surface_effect_44be40(std::int32_t file_index, std::int32_t texture_index,
        IDirect3DSurface9* source, const tagRECT* dest_rect,
        const tagRECT* source_rect, std::int32_t effect);

    // Text.
    NativeTextDrawResult8 submit_text_44fff0(
        IDirect3DBaseTexture9* texture, SprtDataInf* sprite,
        std::int32_t horizontal_offset, std::int32_t layer,
        std::uint32_t color, const char* formatted,
        std::int32_t bit10, std::int32_t font, std::int32_t align,
        const NativeTextTransform4* transform, std::int32_t mode,
        std::function<void()> callback);
    NativeTextDrawResult8 __cdecl draw_44b020(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t align, std::int32_t mode,
        std::function<void()> callback, const char* format, ...);
    NativeTextDrawResult8 __cdecl draw_formatted_text_44ac20(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t horizontal, std::int32_t align,
        std::int32_t mode, std::function<void()> callback,
        const char* format, ...);
    NativeTextDrawResult8 __cdecl draw_centered_text_44add0(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t align, std::int32_t mode,
        std::function<void()> callback, const char* format, ...);

    // Quads.
    void setup_quad_a(SprtInf*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*);
    void setup_quad_b(SprtInf*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*);
    void project_corners_43eb40(SprtInf* animation,
                                FVector* a, FVector* b, FVector* c, FVector* d);
    void project_rotated_corners_43ef20(SprtInf* animation,
                                        FVector* a, FVector* b, FVector* c, FVector* d);
    std::int32_t render_quad(SprtInf*, std::int32_t mode);
    std::int32_t draw_quad_mode0(SprtInf* animation);
    std::int32_t draw_quad_mode1(SprtInf* animation);
    std::int32_t draw_quad_mode2(SprtInf* animation);
    std::int32_t draw_quad_mode4(SprtInf* animation);
    std::int32_t draw_quad_mode5(SprtInf* animation);
    std::int32_t prepare_quad_mode4(SprtInf* animation);
    void prepare_quad_mode5(SprtInf* animation);
    IDirect3DBaseTexture9* texture_for_sprite(std::uint32_t);
    void prepare_texture_states(SprtInf*);
    void bind_native_texture_state(SprtInf*);
    void select_render_color_mode(std::uint8_t);
    std::int32_t append_quad(sprtVERTEXC*);

    // Detailed modes and primitive shapes.
    // Original mode6 projected quad helper: six float parameters and one
    // 2-float output pointer; native RET 0x1C, no additional instance.
    void transform_projected_xy(Vector2* output, float x, float y,
                                float sine, float cosine, float tx, float ty);
    std::int32_t prepare_complex_mode6(SprtInf*);       // full original 0x00440340, strict exact
    std::int32_t draw_complex_mode6(SprtInf*);             // 0x004408B0 native thiscall
    std::int32_t prepare_simple_mode7(SprtInf*);          // actual original 0x00441430; EAX=0, RET 4
    std::int32_t draw_simple_mode7(SprtInf*);              // 0x00441C00
    std::int32_t draw_simple_mode8(SprtInf*);              // 0x00441F00
    std::int32_t draw_strip_mode9(SprtInf*, void*, int);   // 0x00445350
    std::int32_t draw_strip_mode11(SprtInf*, void*, int);  // 0x00445130
    std::int32_t draw_mesh_2425(SprtInf*, void*, int);     // 0x00443020

    // Complete original native 1204B/354-x86 polygon outline strict exact;
    // returns EAX=0/RET 0x18, reserves count+1 but publishes only count
    // vertices to its mutable cursor after writing 2*count records.
    std::int32_t draw_polygon_outline_43d370(std::int32_t count,
        const Vector2* origin, const Vector2* points, const std::uint32_t* colors,
        float thickness, std::uint8_t closed);
    // Whole original native 455B colored vertex renders: fan >=3, line >=2.
    // Both return EAX zero and RET 0x10, with a 0x20 native frame.
    std::int32_t draw_vertex_fan_43cb70(std::int32_t count, const Vector2* origin,
                                        const Vector2* points, const std::uint32_t* colors);
    std::int32_t draw_vertex_line_43d1a0(std::int32_t count, const Vector2* origin,
                                         const Vector2* points, const std::uint32_t* colors);
    // Native original 1980B rectangle source is int-returning, RET 0x24.
    std::int32_t draw_rect_439a00(float, float, float, float, float,
                           std::uint32_t, std::uint32_t, int, int);
    // Original whole 755B simple triangle fan EAX=0/RET 0x1C.
    std::int32_t draw_shape_43b960(float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Original 541B simple circle LINESTRIP EAX-zero/RET 0x18.
    std::int32_t draw_shape_43bc60(float, float, float, float, int, std::uint32_t);
    // Original 766B inner/outer polar TRIANGLESTRIP EAX-zero/RET 0x20.
    std::int32_t draw_shape_43be80(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // 240B original double-pass outline returns EAX zero, RET 0x24.
    std::int32_t draw_shape_43a1c0(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Native mode26 pushes SprtInf flag words +0x4AC AND +0x4A8;
    // callee 0x0043CD40 ends in RET 0x20, eight stack arguments.
    // Whole original 1116B two-point LINESTRIP EAX=0/RET 0x20.
    std::int32_t draw_shape_43cd40(float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Original 2169B closed line-strip returns EAX=0 / RET 0x24, not void.
    std::int32_t draw_shape_43b0e0(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Native 1601B triangle draw returns EAX zero, RET 0x24.
    std::int32_t draw_shape_43e2c0(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Original 863B elliptic TRIANGLEFAN EAX=0, RET 0x20.
    std::int32_t draw_shape_43c180(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Whole original 375B single point, EAX=0/RET 0xC.
    std::int32_t draw_shape_43d830(float, float, std::uint32_t);
    // Native mode33 consumes BOTH packed colors; callee RET 0x20.
    // Original 660B elliptic LINESTRIP EAX=0, RET 0x20.
    std::int32_t draw_shape_43c4e0(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Whole original 1001B rotated TRIANGLESTRIP EAX=0/RET 0x24.
    std::int32_t draw_shape_43c780(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // 1174B original center+rounded ring returns EAX zero, RET 0x24.
    std::int32_t draw_shape_43a2b0(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Original whole 971B rounded line strip EAX=0/RET 0x20.
    std::int32_t draw_shape_43a750(float, float, float, float, float, float, int,
                            std::uint32_t);
    // Original whole 1468B ring emitter: EAX=0 and RET 0x28, not void.
    std::int32_t draw_shape_43ab20(float, float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Whole original 809B alternating triangle fan, RET 0x20.
    std::int32_t draw_shape_43d9b0(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Whole original 583B alternating LINESTRIP, RET 0x1C.
    std::int32_t draw_shape_43dce0(float, float, float, float, float, int, std::uint32_t);
    // Original whole 899B alternating polar TRIANGLESTRIP EAX=0/RET 0x24.
    std::int32_t draw_shape_43df30(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
};

extern SprtCtrlInf* current_animation_pool;
// Four corner vertices shared by the quad draw modes.
extern sprtVERTEXC native_quad_vertices[4];

#if defined(_M_IX86)
static_assert(offsetof(SprtCtrlInf, worker_4) == 4);
static_assert(offsetof(SprtCtrlInf, capture_requests) == 0x18);
static_assert(offsetof(SprtCtrlInf, resident_dc) == 0xdc);
static_assert(offsetof(SprtCtrlInf, renderers) == 0x6c8);
static_assert(offsetof(SprtCtrlInf, pool) == 0x710);
static_assert(offsetof(SprtCtrlInf, free_head) == 0x6000718);
static_assert(offsetof(SprtCtrlInf, files) == 0x6000730);
static_assert(offsetof(SprtCtrlInf, matrix) == 0x60007d8);
static_assert(offsetof(SprtCtrlInf, resident_6000818) == 0x6000818);
static_assert(offsetof(SprtCtrlInf, corner_vertex_buffer) == 0x6000e1c);
static_assert(offsetof(SprtCtrlInf, corners) == 0x6000e20);
static_assert(offsetof(SprtCtrlInf, textured_vertices) == 0x6000e74);
static_assert(offsetof(SprtCtrlInf, colored_vertices) == 0x7c00e80);
static_assert(offsetof(SprtCtrlInf, generation) == 0x7d40e88);
static_assert(offsetof(SprtCtrlInf, draw_color) == 0x7d40e8c);
static_assert(offsetof(SprtCtrlInf, color_override) == 0x7d40e90);
static_assert(sizeof(SprtCtrlInf) == 0x7d40e94);
#endif

} // namespace th20
