#include "FloatConstants.hpp"
#include "WeaponStoneInfo.hpp"
#include "RenderMesh.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Player.hpp"
#include "Weapon.hpp"
#include "WindowState.hpp"
#include "DiagnosticAllocator.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "Angle.hpp"
#include "ScalarMath.hpp"

namespace th20 {
namespace {
constexpr std::int32_t progress_mesh_fade_start_frame = 60;
constexpr std::int32_t progress_mesh_lifetime_frames = 80;
}

void WeaponStoneInf::update_progress_mesh() {
    if (mesh!=nullptr) {
        if (progress_mesh_timer.at_least(progress_mesh_lifetime_frames)) {
            process_allocator->release_object(mesh);
            mesh=nullptr;
        } else {
            FVector center=player_record(0)->main_stone_value()!=7
                ? player(0)->position_ref() : *main_stone->phase_position();
            const float mesh_radius=120.0f;
            mesh->initialize(center.x-mesh_radius,
                center.y-mesh_radius,
                mesh_radius*constants::two,
                mesh_radius*constants::two);

            center.x+=static_cast<float>(window_state.mesh_view_x(view_index));
            center.y+=static_cast<float>(window_state.mesh_view_y(view_index));

            Angle frame_phase;
            Angle wave;
            // Preserve the native normalization and its floating-point status effects.
            frame_phase=(static_cast<float>(static_cast<std::int32_t>(progress_mesh_timer))*
                constants::pi)/constants::ten;
            auto* point=mesh->positions;
            auto* vertex=mesh->vertices;
            for (std::int32_t column=0;column<mesh->columns;++column) {
                for (std::int32_t row=0;row<mesh->rows;++row) {
                    FVector radial_offset=*point-center;
                    float distance=bullet_velocity_magnitude(radial_offset);
                    if (-(constants::three_hundred_eighty_four+constants::thirty_two)/
                        constants::two+
                        static_cast<float>(window_state.mesh_view_x(view_index))>point->x ||
                        point->x>((constants::three_hundred_eighty_four+constants::thirty_two)/
                        constants::two)+
                        static_cast<float>(window_state.mesh_view_x(view_index)) ||
                        static_cast<float>(window_state.mesh_view_y(view_index)-32)>point->y ||
                        point->y>constants::four_hundred_forty_eight+constants::thirty_two+
                        static_cast<float>(window_state.mesh_view_y(view_index))) {
                        goto next_vertex;
                    }
                    if (distance<=mesh_radius) {
                        distance/=mesh_radius;
                        vertex->color=0xffffffffu;
                        if (constants::four_fifths<distance) {
                            vertex->channels.alpha=static_cast<std::uint8_t>(
                                static_cast<std::int32_t>(constants::two_hundred_fifty_five-
                                ((distance-constants::four_fifths)*
                                constants::two_hundred_fifty_five)/constants::one_fifth));
                        }

                        if (progress_mesh_timer.greater_than(progress_mesh_fade_start_frame)) {
                            vertex->channels.alpha=static_cast<std::uint8_t>(
                                (vertex->channels.alpha*(progress_mesh_lifetime_frames-
                                static_cast<std::int32_t>(progress_mesh_timer)))/20);
                        }

                        wave=(constants::pi*constants::two)*distance;
                        wave-=((static_cast<float>(static_cast<std::int32_t>(progress_mesh_timer))*constants::pi)/
                            constants::two)/static_cast<float>(constants::sixty);
                        radial_offset.x=scalar_math::sine(static_cast<float>(wave))*
                            distance*constants::half*radial_offset.x;
                        radial_offset.y=scalar_math::sine(static_cast<float>(wave))*
                            distance*constants::half*radial_offset.y;
                        vertex->position+=radial_offset;

                        if (-(constants::three_hundred_eighty_four+constants::thirty_two)/
                            constants::two+
                            static_cast<float>(window_state.mesh_view_x(view_index))>vertex->position.x) {
                            vertex->position.x=-(constants::three_hundred_eighty_four+constants::thirty_two)/
                            constants::two+
                            static_cast<float>(window_state.mesh_view_x(view_index));
                        } else if (vertex->position.x>(constants::three_hundred_eighty_four+constants::thirty_two)/
                            constants::two+
                            static_cast<float>(window_state.mesh_view_x(view_index))) {
                            vertex->position.x=(constants::three_hundred_eighty_four+constants::thirty_two)/
                            constants::two+
                            static_cast<float>(window_state.mesh_view_x(view_index));
                        }

                        if (static_cast<float>(window_state.mesh_view_y(view_index)-32)>vertex->position.y) {
                            vertex->position.y=static_cast<float>(window_state.mesh_view_y(view_index))+
                            constants::negative_thirty_two;
                        } else if (vertex->position.y>constants::four_hundred_forty_eight+constants::thirty_two+
                            static_cast<float>(window_state.mesh_view_y(view_index))) {
                            vertex->position.y=constants::four_hundred_forty_eight+constants::thirty_two+
                            static_cast<float>(window_state.mesh_view_y(view_index));
                        }
                        vertex->position.z=0.0f;
                        point->z=0.0f;
                    } else {
                        vertex->channels.alpha=0;
                    }
                next_vertex:
                    ++point;
                    ++vertex;
                }
            }

            mesh->update_strips();
            progress_mesh_timer++;
        }
    }
}
}
