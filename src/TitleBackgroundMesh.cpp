#include "TitleInf.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "LockRegistry.hpp"

namespace th20 {
extern void* native_scene_task_5c6124;
extern std::int32_t native_screen_draw_extent_x_5b87f8;
extern std::int32_t native_screen_draw_extent_y_5b87fc;

void TitleWaveColor::operator=(std::uint32_t packed) {
    alpha = (packed & 0xff000000u) >> 24;
    red = (packed & 0xff0000u) >> 16;
    green = (packed & 0xff00u) >> 8;
    blue = packed & 0xffu;
}

void TitleInf::create_background_mesh() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    process_allocator->release_object(background_mesh);
    background_mesh = nullptr;
    background_mesh = nullptr;
    background_mesh = process_allocator->allocate_object<RenderMesh>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\title.cpp:5302 RenderMeshInf",
        64, 48, 1, 0);
    background_mesh->initialize_surface_grid(0.0f, 0.0f,
        static_cast<float>(native_screen_draw_extent_x_5b87f8),
        static_cast<float>(native_screen_draw_extent_y_5b87fc));
    wave_angle = 0.0f;
    background_mesh->set_update_callback([](Animation*) {
        static_cast<TitleInf*>(native_scene_task_5c6124)->update_background_wave();
        return 0;
    });
    wave_color = 0xffd0d0d0u;
    wave_position = -3000.0f;
}
} // namespace th20
