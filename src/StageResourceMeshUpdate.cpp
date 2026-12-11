#include "StageResource.hpp"
#include "Angle.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

#include <cstdint>

namespace th20 {
extern const float native_pi_56e0f0;
extern const float native_mesh_origin_x_56fa6c;
extern const float native_mesh_phase_column_56fa20;
extern const float native_mesh_phase_row_56fa24;
extern const float native_mesh_frame_x_56fa28;
extern const float native_eighty_56fa30;
extern const float native_mesh_amplitude_24_56f7b4;
extern const float native_screen_height_128_56cd98;
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_height_448_56d7c0;

void __fastcall StageBackgroundFogOwner::update_meshes() {
    for (std::int32_t mesh_index = 0; mesh_index < 2; ++mesh_index) {
        if (scalars.mesh_addresses[mesh_index] != 0) {
            Vector3* position = reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->positions;
            Vector3 displacement;
            Angle phase_x = mesh_phase_x[mesh_index];
            Angle phase_y = mesh_phase_y[mesh_index];
            SpriteTexturedVertex* vertex;

            if (mesh_mode == 1) {
                reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->initialize(native_mesh_origin_x_56fa6c, 0.0f,
                                 native_screen_rect_inner_width_384_56cda4,
                                 native_screen_height_128_56cd98);
                vertex = reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->vertices;
                for (std::int32_t column = 0; column < reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->columns; ++column) {
                    for (std::int32_t row = 0; row < reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows; ++row) {
                        vertex->channels.alpha = 0xc0;
                        const float row_weight = native_mesh_amplitude_24_56f7b4 -
                            static_cast<float>(row) * native_mesh_amplitude_24_56f7b4 /
                            static_cast<float>(reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows - 1);
                        displacement.x = scalar_math::sine(static_cast<float>(phase_x)) * row_weight;
                        displacement.y = scalar_math::sine(static_cast<float>(phase_y)) * row_weight;
                        if (column != 0 && row != 0 &&
                            column != reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->columns - 1 && row != reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows - 1) {
                            vertex->position += displacement;
                            vertex->position.z = 0.0f;
                            position->z = 0.0f;
                        }
                        phase_x += native_pi_56e0f0 / native_mesh_phase_row_56fa24;
                        ++position;
                        ++vertex;
                    }
                    phase_y -= native_pi_56e0f0 / native_mesh_phase_column_56fa20;
                }
                mesh_phase_x[mesh_index] += native_pi_56e0f0 / native_mesh_frame_x_56fa28;
                mesh_phase_y[mesh_index] += native_pi_56e0f0 / native_eighty_56fa30;
            } else if (mesh_mode == 2) {
                reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->initialize(native_mesh_origin_x_56fa6c, 0.0f,
                                 native_screen_rect_inner_width_384_56cda4,
                                 native_screen_height_448_56d7c0);
                vertex = reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->vertices;
                for (std::int32_t column = 0; column < reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->columns; ++column) {
                    for (std::int32_t row = 0; row < reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows; ++row) {
                        vertex->channels.alpha = 0xc0;
                        const float row_weight = native_mesh_amplitude_24_56f7b4 -
                            static_cast<float>(row) * native_mesh_amplitude_24_56f7b4 /
                            static_cast<float>(reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows - 1);
                        displacement.x = scalar_math::sine(static_cast<float>(phase_x)) * row_weight;
                        displacement.y = scalar_math::sine(static_cast<float>(phase_y)) * row_weight;
                        if (column != 0 && row != 0 &&
                            column != reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->columns - 1 && row != reinterpret_cast<RenderMesh*>(static_cast<std::uintptr_t>(scalars.mesh_addresses[mesh_index]))->rows - 1) {
                            vertex->position += displacement;
                            vertex->position.z = 0.0f;
                            position->z = 0.0f;
                        }
                        phase_x += native_pi_56e0f0 / native_mesh_phase_row_56fa24;
                        ++position;
                        ++vertex;
                    }
                    phase_y -= native_pi_56e0f0 / native_mesh_phase_column_56fa20;
                }
                mesh_phase_x[mesh_index] += native_pi_56e0f0 / native_mesh_frame_x_56fa28;
                mesh_phase_y[mesh_index] += native_pi_56e0f0 / native_eighty_56fa30;
                mesh_timers[mesh_index]++;
            }
        }
    }
}

} // namespace th20
