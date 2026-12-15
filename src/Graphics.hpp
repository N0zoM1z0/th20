#pragma once
#include "Configuration.hpp"
#include "Viewport.hpp"
#include "NativeGraphicsModeActionBase.hpp"
#include "GraphicsApi.hpp"
#include "AnimationHandle.hpp"
#include "TaskInfo.hpp"
#include "Worker.hpp"
#include <type_traits>
namespace th20 {
class AnimationFile;
struct GraphicsFlags {
    std::uint32_t bit0:1, bit1:1, bit2:1, bit3:1, bit4:1, bits5_6:2;
    std::uint32_t bit7:1, bit8:1, bit9:1, bit10:1, bit11:1, bit12:1, bit13:1, retained:18;
    GraphicsFlags();
};
// Complete native owner: two matrices, three presentation records, six
// viewports and two actual Workers. Unknown scalar roles retain offsets.
struct Graphics : NativeGraphicsModeAction {
    void* object_00;
    void set_instance_handle(void* instance);
    graphics_api::Direct3D* direct3d;
    graphics_api::Device* device;
    graphics_api::WindowRect window_rectangle;
    graphics_api::InputDeviceCaps input_device_caps;
    graphics_api::WindowHandle window_handle;
    TransformMatrix view, projection;
    NativeViewport viewport;
    graphics_api::Presentation presentation, saved_presentation, alternate_presentation;
    graphics_api::DisplayMode adapter_mode;
    graphics_api::Resource* resource_19c;
    graphics_api::Resource* resource_1a0;
    graphics_api::Resource* resource_1a4;
    std::uint32_t field_1a8;
    Animation* surface_sprite_0;
    Animation* surface_sprite_1;
    Animation* surface_sprite_2;
    Animation* surface_sprite_3;
    Animation* surface_sprite_4;
    std::uint32_t field_1c0;
    AnimationHandle handle_1c4;
    Configuration configuration;
    ViewportState viewports[6];
    ViewportState* current_viewport;
    std::uint32_t field_b04;
    std::int32_t field_b08, field_b0c, field_b10;
    std::uint32_t field_b14, field_b18, field_b1c, field_b20, field_b24, field_b28;
    // Written 3 when WinMain recreates the device and 2 after a successful
    // Reset in a present; no reader is known.
    std::uint32_t device_reset_status;
    std::uint32_t field_b30, disable_vsync, graphics_ready, render_counter;
    AnimationFile* surface_animation;
    std::uint32_t field_b44;
    GraphicsFlags flags;
    std::uint32_t startup_seed, field_b50;
    graphics_api::DeviceCaps device_caps;
    std::uint8_t* snapshot_pixels;
    std::int32_t snapshot_pitch;
    char snapshot_path[260];
    Worker worker_0, worker_1;
    std::uint32_t field_db0, field_db4;
    // Cached D3DRS_FOGENABLE value; each drawn frame stores 0xFF so the next
    // fog enable or disable reaches the device.
    std::uint32_t fog_enable_state;
    std::uint32_t field_dbc, version_data_size;
    void* dynamic_buffer;
    TaskInfo* startup_scene;
    std::uint32_t field_dcc, field_dd0, field_dd4;
    // Seconds the last frame runner spent between its start and end.
    double update_duration;
    std::uint32_t clear_color;
    Graphics() noexcept;
    ~Graphics();
    AnimationHandle create_grid_strip(std::int32_t rows,std::int32_t script);
    AnimationHandle create_surface_strip(std::int32_t rows,std::int32_t script);
    std::int32_t uses_preloaded_music() const;
    AnimationFile* surface_animation_file();
    std::int32_t play_front_dialogue_voice_4d9b50(std::int32_t selector,
                                                   std::int32_t voice_id);
    graphics_api::Device* get_device();
    graphics_api::Direct3D* get_direct3d() const;
    void set_direct3d(graphics_api::Direct3D* value);
    graphics_api::Device** device_slot();
    void release_direct3d();
    void release_device();
    std::int32_t start_background_task(void (&task)(void*), void* argument);
    // The locked target's texture-format predicate is a constant-zero method.
    std::int32_t texture_format_mode();
    std::int32_t load_configuration(const char* filename);
    std::int32_t save_configuration();
    std::int32_t write_snapshot_4de040(const char* path);
    std::int32_t field_b0c_value() const;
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
    void bail_out_4d9e30();
    void fail_load();
    std::int32_t stop_background_music();
    void initialize_viewports();
    void set_view_offset(std::int32_t x, std::int32_t y);
    void apply_render_offset();
    void release_scenes_4dd730();
    std::int32_t update_scene_4da540();
    void set_next_scene_4be250(std::int32_t scene);
    // Release and recreate the three surface targets around a device Reset.
    void release_surface_targets();
    void create_surface_targets();
};
// Production global definition/startup and destruction remain open.
extern Graphics process_graphics;
extern const graphics_api::TextureFormat texture_api_formats[9];
std::uint32_t select_texture_format(std::uint32_t format);
static_assert(std::is_empty_v<NativeGraphicsModeAction>);
static_assert(std::is_base_of_v<NativeGraphicsModeAction, Graphics>);
#if defined(_M_IX86)
static_assert(sizeof(Graphics)==0xde8);
static_assert(offsetof(Graphics,configuration)==0x1c8);
static_assert(offsetof(Graphics,viewports)==0x278);
static_assert(offsetof(Graphics,device_caps)==0xb54);
static_assert(offsetof(Graphics,worker_0)==0xd90);
static_assert(offsetof(Graphics,update_duration)==0xdd8);
static_assert(offsetof(Graphics,presentation)==0xe4);
static_assert(offsetof(Graphics,device_reset_status)==0xb2c);
static_assert(offsetof(Graphics,fog_enable_state)==0xdb8);
static_assert(offsetof(Graphics,configuration)+offsetof(Configuration,frame_skip)==0x244);
static_assert(offsetof(Graphics,configuration)+offsetof(Configuration,presentation_mode)==0x249);
#endif
}
