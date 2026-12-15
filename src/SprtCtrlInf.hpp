#pragma once
#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Worker.hpp"
#include "Matrix4.hpp"
#include "SpriteVertices.hpp"
#include "HandleGeneration.hpp"
#include "TextTypes.hpp"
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
struct AnmGroupHeader;
struct SprtGroupInf;

// One of four pending surface copies at +0x18: a rectangle of a loaded
// file texture copied into a destination rectangle at the next frame.
// file_index is -1 for a free slot. The window frame queues requests and
// SprtCtrlInf::prepare_frame performs them.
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
    SprtID spawn_normal(SprtInf* anim);
    SprtID spawn_main_front(SprtInf* anim);
    SprtID spawn_secondary_back(SprtInf* anim);
    SprtID spawn_secondary_front(SprtInf* anim);
    int classify_primary(int identifier);
    int classify_secondary(int identifier);
};

struct RendererGroupArray {
    RendererGroup records[1];
    RendererGroupArray() noexcept;
    RendererGroup& operator[](std::size_t index);
};
void __fastcall apply_renderer_staging(RendererGroup* renderer);

// The sprite manager (SprtCtrlInf, core/main.cpp:173 and
// SprtCtrlInf::getSprt(SprtID) in RTTI). It owns the SprtInf pool, the loaded
// SprtGroupInf files, the vertex staging buffers and every draw routine; the
// single instance is published through current_animation_pool.
class SprtCtrlInf {
public:
    std::uint8_t texture_combine_cache = 0;
    Worker unused_worker;
    std::uint32_t unused_word_after_worker = 0;
    SurfaceCaptureRequest capture_requests[4];
    std::uint32_t script_load_count = 0, unread_frame_counter = 0, texture_state_bind_count = 0, draw_call_count = 0;
    float viewport_origin_x = 0, viewport_origin_y = 0, viewport_offset_x = 0, viewport_offset_y = 0;
    std::uint32_t staged_draw_count = 0;
    SprtInf fallback_animation;
    std::int32_t selected_view = 0, spawn_view = 0;
    RendererGroupArray renderers;
    AnimationPool pool;
    std::uint32_t unread_pool_reset_word = 0, unread_device_setup_word = 0;
    IntrusiveLink<SprtInf> free_head;
    IntrusiveLink<SprtInf>* free_tail = nullptr;
    std::array<SprtGroupInf*, 42> files{};
    Matrix4 matrix;
    SprtInf unused_resident_animation;
    // Four bytes between the resident SprtInf and the next field; the
    // constructor does not write them.
    std::uint32_t unused_tail_word;
    std::uint32_t unused_cache_word = 0, texture_factor_cache = 0;
    std::int32_t texture_id = 0;
    std::uint8_t blend_mode_cache = 0, unread_state_cache = 0, vertex_stream_cache = 0;
    std::uint8_t unread_color_cache = 0, unread_draw_mode = 0, unused_cache_byte = 0;
    std::uint8_t filter_mode_cache = 0, address_u_cache = 0, address_v_cache = 0;
    SprtDataInf* cached_sprite = nullptr;
    IDirect3DVertexBuffer9* corner_vertex_buffer = nullptr;
    SpriteCorner corners[4];
    std::uint32_t quad_count = 0;
    sprtVERTEXC textured_vertices[0x100000];
    sprtVERTEXC* textured_current = nullptr;
    sprtVERTEXC* textured_begin = nullptr;
    std::uint32_t unread_colored_count = 0;
    SpriteColoredVertex colored_vertices[0x10000];
    SpriteColoredVertex* colored_current = nullptr;
    SpriteColoredVertex* colored_begin = nullptr;
    HandleGeneration generation;
    PackedColor draw_color;
    std::uint32_t color_override = 0;

    SprtCtrlInf() noexcept;
    void load_resources();
    std::int32_t postload_group(SprtGroupInf*, std::uint32_t, std::int32_t, std::int32_t, struct AnmGroupHeader*);
    SprtGroupInf* postload_file(SprtGroupInf*);
    bool files_ready();
    SprtGroupInf* find_file(std::string_view filename);
    std::int32_t service_file_loads();
    void release_vertex_buffer();
    void set_draw_tint(std::uint32_t color);
    int prefer_alternate();
    RendererGroup* choose_renderer(int view);
    SprtID assign_handle(SprtInf* anim);
    int select_renderer_group(int identifier);
    void clear_view_selection();
    void reset_layer_marker();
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
    void set_handle_secondary_scale(std::uint32_t index, float x, float y);
    void update_descendants(std::uint32_t handle, std::int32_t event);
    void queue_retired_animation(SprtInf* animation, IntrusiveList<SprtInf>* pending);
    int belongs_to_pool(SprtInf* animation);
    void set_animation_position(SprtInf* animation, const FVector& position);
    void reset_staging_buffers();

    // Device-loss and per-stage render-state resets.
    void frame_lost();
    void frame_restored();
    void invalidate_blend_mode_cache();
    void invalidate_state_cache();
    void invalidate_vertex_stream_cache();
    void invalidate_texture_cache();
    void invalidate_draw_mode();
    void reset_sprite_cache();
    void reset_color_cache();
    void common_init();
    void reset_draw_cache();
    void invalidate_draw_owner();
    void set_draw_mode(std::uint8_t mode);
    void reset_after_stage_draw();

    // Files and textures.
    SprtGroupInf* load_file(std::int32_t index, const char* filename);
    SprtGroupInf* find_or_load_file(std::int32_t index, const char* filename);
    SprtGroupInf* preload_anm(std::uint32_t index, const char* filename);
    std::int32_t parse_group(SprtGroupInf* file,
        std::int32_t index, const AnmGroupHeader* header);
    void detach_file(SprtGroupInf* file, char flag);
    void cleanup_texture(SprtGroupTexInf* record);
    void release_file_slot(std::int32_t index);
    void retire_file_animations(std::int32_t index, char preserve_kept_animations);
    void finalize_uploaded_texture(IDirect3DTexture9* texture);
    std::int32_t create_embedded_texture(SprtGroupTexInf*, const EmbeddedTextureHeader*,
        std::int32_t, std::int32_t, std::int32_t);
    std::int32_t refresh_texture(SprtGroupTexInf*, const std::uint8_t*, std::uint32_t,
        std::int32_t, std::int32_t, std::int32_t);
    std::int32_t create_uploaded_texture(
        SprtGroupTexInf* record, std::int32_t format_index,
        std::int32_t unused_argument,
        std::int32_t width, std::int32_t height,
        std::int32_t left, std::int32_t top,
        std::int32_t clipped_width, std::int32_t clipped_height);

    // Surface copies queued by the window frame.
    void prepare_frame();
    std::int32_t queue_sprite_capture(SprtID handle, std::int32_t x, std::int32_t y,
        std::int32_t width, std::int32_t height);
    std::int32_t queue_capture(std::int32_t file, std::int32_t texture,
        std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
        std::int32_t dest_x, std::int32_t dest_y, std::int32_t dest_width, std::int32_t dest_height);
    void blit_surface_rect(const SurfaceCaptureRequest* command);
    void blit_surface_effect(std::int32_t file_index, std::int32_t texture_index,
        IDirect3DSurface9* source, const tagRECT* dest_rect,
        const tagRECT* source_rect, std::int32_t effect);

    // Text.
    TextExtent submit_text(
        IDirect3DBaseTexture9* texture, SprtDataInf* sprite,
        std::int32_t horizontal_offset, std::int32_t layer,
        std::uint32_t color, const char* formatted,
        std::int32_t outline_disabled, std::int32_t font, std::int32_t align,
        const TextRect* transform, std::int32_t mode,
        std::function<void()> callback);
    TextExtent __cdecl draw_right_aligned_text(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t align, std::int32_t mode,
        std::function<void()> callback, const char* format, ...);
    TextExtent __cdecl draw_formatted_text(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t horizontal, std::int32_t align,
        std::int32_t mode, std::function<void()> callback,
        const char* format, ...);
    TextExtent __cdecl draw_centered_text(
        SprtInf* animation, std::int32_t layer, std::uint32_t color,
        std::int32_t font, std::int32_t align, std::int32_t mode,
        std::function<void()> callback, const char* format, ...);

    // Quads.
    void setup_quad_a(SprtInf*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*);
    void setup_quad_b(SprtInf*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*, sprtVERTEXC*);
    void project_axis_aligned_corners(SprtInf* animation,
                                FVector* a, FVector* b, FVector* c, FVector* d);
    void project_rotated_corners(SprtInf* animation,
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
    // Mode-6 projected quad helper: rotates and translates (x, y) and writes
    // two floats to output.
    void transform_projected_xy(Vector2* output, float x, float y,
                                float sine, float cosine, float tx, float ty);
    std::int32_t prepare_complex_mode6(SprtInf*);       // 0x00440340
    std::int32_t draw_complex_mode6(SprtInf*);             // 0x004408B0
    std::int32_t prepare_simple_mode7(SprtInf*);          // 0x00441430; returns 0
    std::int32_t draw_simple_mode7(SprtInf*);              // 0x00441C00
    std::int32_t draw_simple_mode8(SprtInf*);              // 0x00441F00
    std::int32_t draw_strip_mode9(SprtInf*, void*, int);   // 0x00445350
    std::int32_t draw_strip_mode11(SprtInf*, void*, int);  // 0x00445130
    std::int32_t draw_world_strip(SprtInf*, void*, int);     // 0x00443020

    // Primitive draws below all return 0.
    // Polygon outline: reserves count+1 vertices but publishes only count
    // to the cursor after writing 2*count records.
    std::int32_t draw_polygon_outline(std::int32_t count,
        const Vector2* origin, const Vector2* points, const std::uint32_t* colors,
        float thickness, std::uint8_t closed);
    // Colored vertex fan (at least 3 points) and line (at least 2 points).
    std::int32_t draw_vertex_fan(std::int32_t count, const Vector2* origin,
                                        const Vector2* points, const std::uint32_t* colors);
    std::int32_t draw_vertex_line(std::int32_t count, const Vector2* origin,
                                         const Vector2* points, const std::uint32_t* colors);
    // Filled rectangle.
    std::int32_t draw_rect(float, float, float, float, float,
                           std::uint32_t, std::uint32_t, int, int);
    // Triangle fan.
    std::int32_t draw_simple_fan(float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Circle as a line strip.
    std::int32_t draw_simple_line(float, float, float, float, int, std::uint32_t);
    // Ring between inner and outer radii, as a triangle strip.
    std::int32_t draw_polar_strip(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Outlined rectangle drawn in two passes.
    std::int32_t draw_outlined_rect(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Line strip between two points. Mode 26 passes the SprtInf flag words
    // at +0x4AC and +0x4A8 (0x0043CD40).
    std::int32_t draw_two_point_line(float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Closed line strip.
    std::int32_t draw_closed_line_strip(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Triangle.
    std::int32_t draw_triangle(float, float, float, float, float,
                            std::uint32_t, std::uint32_t, int, int);
    // Elliptic triangle fan.
    std::int32_t draw_elliptic_fan(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Single point.
    std::int32_t draw_point(float, float, std::uint32_t);
    // Elliptic line strip. Mode 33 passes both packed colors.
    std::int32_t draw_elliptic_line(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Rotated ring as a triangle strip.
    std::int32_t draw_rotated_ring(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Center point plus rounded ring.
    std::int32_t draw_rounded_fan(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Rounded line strip.
    std::int32_t draw_rounded_line(float, float, float, float, float, float, int,
                            std::uint32_t);
    // Ring emitter.
    std::int32_t draw_ring(float, float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Triangle fan with alternating colors.
    std::int32_t draw_alternate_fan(float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    // Line strip with alternating colors.
    std::int32_t draw_alternate_line(float, float, float, float, float, int, std::uint32_t);
    // Polar triangle strip with alternating colors.
    std::int32_t draw_alternate_strip(float, float, float, float, float, float, int,
                            std::uint32_t, std::uint32_t);
    std::int32_t create_dynamic_texture(
        SprtGroupTexInf* record, std::int32_t width, std::int32_t height, std::int32_t format);
    std::int32_t create_render_target(
        SprtGroupTexInf* record, std::int32_t width, std::int32_t height);
};

extern SprtCtrlInf* current_animation_pool;
// Four corner vertices shared by the quad draw modes.
extern sprtVERTEXC screen_quad_vertices[4];

#if defined(_M_IX86)
static_assert(offsetof(SprtCtrlInf, unused_worker) == 4);
static_assert(offsetof(SprtCtrlInf, capture_requests) == 0x18);
static_assert(offsetof(SprtCtrlInf, fallback_animation) == 0xdc);
static_assert(offsetof(SprtCtrlInf, renderers) == 0x6c8);
static_assert(offsetof(SprtCtrlInf, pool) == 0x710);
static_assert(offsetof(SprtCtrlInf, free_head) == 0x6000718);
static_assert(offsetof(SprtCtrlInf, files) == 0x6000730);
static_assert(offsetof(SprtCtrlInf, matrix) == 0x60007d8);
static_assert(offsetof(SprtCtrlInf, unused_resident_animation) == 0x6000818);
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
