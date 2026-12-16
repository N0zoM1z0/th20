#pragma once
#include "Configuration.hpp"
#include "Viewport.hpp"
#include "GraphicsApi.hpp"
#include "AnimationHandle.hpp"
#include "TaskInfo.hpp"
#include "Worker.hpp"
#include <type_traits>
namespace th20 {
class SprtGroupInf;
struct GraphicsFlags {
    // Set when the HAL device was created with hardware vertex processing.
    std::uint32_t hardware_vertex_processing:1;
    // Set once WindowState::initialize_graphics_device configured the device.
    std::uint32_t device_initialized:1;
    // Set when A8R8G8B8 textures are supported on the back-buffer format.
    std::uint32_t argb_textures:1;
    // Set when WinMain recreated the device; cleared after the next frame
    // runs. PauseInf opens the pause menu while it is set.
    std::uint32_t device_recreated:1;
    std::uint32_t unused_after_device_recreated:1;
    // 1 after WM_CLOSE or scene release; loaders stop waiting and the
    // graphics update node requests the quit scene once sub_thread has finished.
    std::uint32_t shutdown_request:2;
    std::uint32_t unused_after_shutdown_request:1, unused_before_redirect:1;
    // While set, request_scene replaces every requested scene with 2.
    // LoadingInf clears it; no writer of 1 is known.
    std::uint32_t redirect_scene_requests:1;
    std::uint32_t unused_after_redirect:1, unused_before_joystick:1;
    // Set when joyGetPosEx answers for either legacy joystick.
    std::uint32_t legacy_joystick_present:1;
    std::uint32_t unused_after_joystick:1, unused_bits:18;
    GraphicsFlags();
};
// Graphics state: two matrices, three presentation records, six viewports
// and two worker threads.
struct Graphics {
    void* instance_handle;
    void set_instance_handle(void* instance);
    graphics_api::Direct3D* direct3d;
    graphics_api::Device* device;
    graphics_api::WindowRect window_rectangle;
    graphics_api::InputDeviceCaps input_device_caps;
    graphics_api::WindowHandle window_handle;
    TransformMatrix view, projection;
    ViewportRect viewport;
    graphics_api::Presentation presentation, saved_presentation, alternate_presentation;
    graphics_api::DisplayMode adapter_mode;
    // Render targets: level 0 of text.anm textures 0 and 1, and the device
    // back buffer. Recreated around a device Reset.
    graphics_api::Resource* scene_target;
    graphics_api::Resource* overlay_target;
    graphics_api::Resource* back_buffer;
    std::uint32_t unused_after_back_buffer;
    // text.anm sprites that composite the render targets: the scene,
    // overlay and front passes, and the window frame around the playfield
    // (game_frame_sprite in game scenes, menu_frame_sprite elsewhere).
    SprtInf* scene_surface_sprite;
    SprtInf* overlay_surface_sprite;
    SprtInf* front_surface_sprite;
    SprtInf* game_frame_sprite;
    SprtInf* menu_frame_sprite;
    std::uint32_t unused_after_surface_sprites;
    // Particle effect spawned with the title transition; GameInf
    // start cancels it.
    SprtID title_transition_effect;
    Configuration configuration;
    ViewportState viewports[6];
    ViewportState* current_viewport;
    std::uint32_t unread_viewport_word;
    std::int32_t current_scene, next_scene, previous_scene;
    std::uint32_t unread_chain_word;
    // 1 when the next game controller starts a new game, 0 when it restarts
    // the current one (scene 12). Read through starting_new_game().
    std::uint32_t new_game;
    std::uint32_t unread_new_game_mode, unused_scene_word, unused_scene_word_next, unused_scene_word_last;
    // Written 3 when WinMain recreates the device and 2 after a successful
    // Reset in a present; no reader is known.
    std::uint32_t device_reset_status;
    std::uint32_t unused_before_vsync_word, disable_vsync, graphics_ready, render_counter;
    // text.anm, loaded by LoadingInf; it also supplies the two offscreen
    // render-target textures and the surface sprites.
    SprtGroupInf* text_anm;
    std::uint32_t unused_after_text_anm;
    GraphicsFlags flags;
    std::uint32_t startup_seed, unused_after_startup_seed;
    graphics_api::DeviceCaps device_caps;
    std::uint8_t* snapshot_pixels;
    std::int32_t snapshot_pitch;
    char snapshot_path[260];
    // sub_thread runs start_background_task loaders ("StartSubThread");
    // snapshot_thread writes screenshots.
    Worker sub_thread, snapshot_thread;
    std::uint32_t scene_update_block, loading_transition_state;
    // Cached D3DRS_FOGENABLE value; each drawn frame stores 0xFF so the next
    // fog enable or disable reaches the device.
    std::uint32_t fog_enable_state;
    std::uint32_t depth_write_state, version_data_size;
    void* dynamic_buffer;
    TaskInf* startup_scene;
    std::uint32_t unused_tail_word, unused_tail_word_next, unused_tail_word_last;
    // Seconds the last frame runner spent between its start and end.
    double update_duration;
    std::uint32_t clear_color;
    Graphics() noexcept;
    ~Graphics();
    SprtID create_grid_strip(std::int32_t rows,std::int32_t script);
    SprtID create_surface_strip(std::int32_t rows,std::int32_t script);
    std::int32_t uses_preloaded_music() const;
    SprtGroupInf* text_anm_file();
    std::int32_t play_front_dialogue_voice(std::int32_t selector,
                                                   std::int32_t voice_id);
    graphics_api::Device* get_device();
    graphics_api::Direct3D* get_direct3d() const;
    void set_direct3d(graphics_api::Direct3D* value);
    graphics_api::Device** device_slot();
    void release_direct3d();
    void release_device();
    std::int32_t start_background_task(void (&task)(void*), void* argument);
    // Always returns zero.
    std::int32_t texture_format_mode();
    std::int32_t load_configuration(const char* filename);
    std::int32_t save_configuration();
    std::int32_t write_snapshot(const char* path);
    std::int32_t next_scene_value() const;
    std::int32_t windowed() const;
    std::uint32_t reference_rasterizer_enabled() const;
    std::int32_t uses_desktop_display_mode() const;
    std::uint32_t fog_disabled() const;
    std::uint32_t direct_input_disabled() const;
    std::uint32_t vsync_disabled() const;
    std::uint32_t text_detection_disabled() const;
    void reset_view_selection();
    std::int32_t preload_stage_music(std::int32_t index, const char* filename);
    // Queues a music fade over SECONDS (0x004D99D0).
    std::int32_t fade_music(float seconds);
    void finish_load();
    void request_scene(std::int32_t scene);
    void bail_out();
    void fail_load();
    std::int32_t stop_background_music();
    void initialize_viewports();
    void set_view_offset(std::int32_t x, std::int32_t y);
    void apply_render_offset();
    void release_scenes();
    std::int32_t update_scene();
    void set_next_scene(std::int32_t scene);
    // Release and recreate the three surface targets around a device Reset.
    void release_surface_targets();
    void create_surface_targets();
    // Viewport selection, clipping and per-pass render state.
    void select_screen_viewport(int mode, int variant);
    void forward_select_screen_viewport(int mode, int variant);
    void set_clip(int value);
    void reset_stage();
    void reset_view();
    int set_render_state(int mode, int value);
    void recompute_current(ViewportState* state, ViewportRect* adjusted);
    void prepare_device(ViewportState* state);
    void recompute_view(ViewportState* state);
    void select_camera_viewport(int index);
};
extern Graphics process_graphics;
extern const graphics_api::TextureFormat texture_api_formats[9];
std::uint32_t select_texture_format(std::uint32_t format);
#if defined(_M_IX86)
static_assert(sizeof(Graphics)==0xde8);
static_assert(offsetof(Graphics,configuration)==0x1c8);
static_assert(offsetof(Graphics,viewports)==0x278);
static_assert(offsetof(Graphics,device_caps)==0xb54);
static_assert(offsetof(Graphics,sub_thread)==0xd90);
static_assert(offsetof(Graphics,update_duration)==0xdd8);
static_assert(offsetof(Graphics,presentation)==0xe4);
static_assert(offsetof(Graphics,back_buffer)==0x1a4);
static_assert(offsetof(Graphics,title_transition_effect)==0x1c4);
static_assert(offsetof(Graphics,new_game)==0xb18);
static_assert(offsetof(Graphics,text_anm)==0xb40);
static_assert(offsetof(Graphics,flags)==0xb48);
static_assert(offsetof(Graphics,device_reset_status)==0xb2c);
static_assert(offsetof(Graphics,fog_enable_state)==0xdb8);
static_assert(offsetof(Graphics,configuration)+offsetof(Configuration,frame_skip)==0x244);
static_assert(offsetof(Graphics,configuration)+offsetof(Configuration,presentation_mode)==0x249);
#endif
}
