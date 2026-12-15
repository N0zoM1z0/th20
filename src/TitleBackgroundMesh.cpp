#include "TitleInf.hpp"
#include "WindowState.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "LockRegistry.hpp"

namespace th20 {

void TitleWaveColor::operator=(std::uint32_t packed) {
    alpha = (packed & 0xff000000u) >> 24;
    red = (packed & 0xff0000u) >> 16;
    green = (packed & 0xff00u) >> 8;
    blue = packed & 0xffu;
}

} // namespace th20

using namespace th20;

void TitleInf::create_background_mesh() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    process_allocator->release_object(background_mesh);
    background_mesh = nullptr;
    background_mesh = nullptr;
    background_mesh = process_allocator->allocate_object<RenderMeshInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\title.cpp:5302 RenderMeshInf",
        64, 48, 1, 0);
    background_mesh->initialize_surface_grid(0.0f, 0.0f,
        static_cast<float>(window_state.scaled_width),
        static_cast<float>(window_state.scaled_height));
    wave_angle = 0.0f;
    background_mesh->set_update_callback([](SprtInf*) {
        current_title->update_background_wave();
        return 0;
    });
    wave_color = 0xffd0d0d0u;
    wave_position = -3000.0f;
}
