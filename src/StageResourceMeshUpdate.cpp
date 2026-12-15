#include "StageScriptProtocol.hpp"
#include "FloatConstants.hpp"
#include "StageResource.hpp"
#include "Angle.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

#include <cstdint>

namespace th20 {

void __fastcall StageBackgroundFogOwner::update_meshes() {
    for (std::int32_t mesh_index = 0; mesh_index < 2; ++mesh_index) {
        if (scalars.meshes[mesh_index] != nullptr) {
            FVector* position = scalars.meshes[mesh_index]->positions;
            FVector displacement;
            Angle phase_x = mesh_phase_x[mesh_index];
            Angle phase_y = mesh_phase_y[mesh_index];
            sprtVERTEXC* vertex;

            if (mesh_mode == std_distortion_mesh::wave_band) {
                scalars.meshes[mesh_index]->initialize(constants::negative_half_playfield_width, 0.0f,
                                 constants::three_hundred_eighty_four,
                                 constants::one_hundred_twenty_eight);
                vertex = scalars.meshes[mesh_index]->vertices;
                for (std::int32_t column = 0; column < scalars.meshes[mesh_index]->columns; ++column) {
                    for (std::int32_t row = 0; row < scalars.meshes[mesh_index]->rows; ++row) {
                        vertex->channels.alpha = 0xc0;
                        const float row_weight = constants::twenty_four -
                            static_cast<float>(row) * constants::twenty_four /
                            static_cast<float>(scalars.meshes[mesh_index]->rows - 1);
                        displacement.x = scalar_math::sine(static_cast<float>(phase_x)) * row_weight;
                        displacement.y = scalar_math::sine(static_cast<float>(phase_y)) * row_weight;
                        if (column != 0 && row != 0 &&
                            column != scalars.meshes[mesh_index]->columns - 1 && row != scalars.meshes[mesh_index]->rows - 1) {
                            vertex->position += displacement;
                            vertex->position.z = 0.0f;
                            position->z = 0.0f;
                        }
                        phase_x += constants::pi / constants::four_point_seven;
                        ++position;
                        ++vertex;
                    }
                    phase_y -= constants::pi / constants::two_point_one;
                }
                mesh_phase_x[mesh_index] += constants::pi / constants::sixty_four;
                mesh_phase_y[mesh_index] += constants::pi / constants::eighty;
            } else if (mesh_mode == std_distortion_mesh::wave_playfield) {
                scalars.meshes[mesh_index]->initialize(constants::negative_half_playfield_width, 0.0f,
                                 constants::three_hundred_eighty_four,
                                 constants::four_hundred_forty_eight);
                vertex = scalars.meshes[mesh_index]->vertices;
                for (std::int32_t column = 0; column < scalars.meshes[mesh_index]->columns; ++column) {
                    for (std::int32_t row = 0; row < scalars.meshes[mesh_index]->rows; ++row) {
                        vertex->channels.alpha = 0xc0;
                        const float row_weight = constants::twenty_four -
                            static_cast<float>(row) * constants::twenty_four /
                            static_cast<float>(scalars.meshes[mesh_index]->rows - 1);
                        displacement.x = scalar_math::sine(static_cast<float>(phase_x)) * row_weight;
                        displacement.y = scalar_math::sine(static_cast<float>(phase_y)) * row_weight;
                        if (column != 0 && row != 0 &&
                            column != scalars.meshes[mesh_index]->columns - 1 && row != scalars.meshes[mesh_index]->rows - 1) {
                            vertex->position += displacement;
                            vertex->position.z = 0.0f;
                            position->z = 0.0f;
                        }
                        phase_x += constants::pi / constants::four_point_seven;
                        ++position;
                        ++vertex;
                    }
                    phase_y -= constants::pi / constants::two_point_one;
                }
                mesh_phase_x[mesh_index] += constants::pi / constants::sixty_four;
                mesh_phase_y[mesh_index] += constants::pi / constants::eighty;
                mesh_timers[mesh_index]++;
            }
        }
    }
}

} // namespace th20
