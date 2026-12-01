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
extern const float native_ten_56e734;
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_half_2_56c8d0;
extern const float native_screen_height_448_56d7c0;
extern const float native_screen_alpha_max_56cd9c;
extern const float native_pi_56e0f0;
extern const float native_polygon_radius32;
extern const float native_screen_negative_32_576360;
extern const float native_progress_mesh_alpha_fade_start_08_573160;
extern const float native_progress_mesh_alpha_fade_span_02_56fbf8;
extern const float native_progress_mesh_wave_amplitude_05_56e0ec;
extern const float native_progress_mesh_wave_period_60_56e048;
namespace {
constexpr std::int32_t progress_mesh_fade_start_frame = 60;
constexpr std::int32_t progress_mesh_lifetime_frames = 80;
}

void WeaponStoneInfo::update_progress_mesh() {
    if (mesh!=nullptr) {
        if (timer_44.at_least(progress_mesh_lifetime_frames)) {
            process_allocator->release_object(mesh);
            mesh=nullptr;
        } else {
            Vector3 center=player_record(0)->field_0c_value()!=7
                ? player(0)->position_ref() : *weapon_28->phase_position();
            const float mesh_radius=120.0f;
            mesh->initialize(center.x-mesh_radius,
                center.y-mesh_radius,
                mesh_radius*native_screen_half_2_56c8d0,
                mesh_radius*native_screen_half_2_56c8d0);

            center.x+=static_cast<float>(window_state.mesh_view_x(view_index));
            center.y+=static_cast<float>(window_state.mesh_view_y(view_index));

            Angle frame_phase;
            Angle wave;
            // Preserve the native normalization and its floating-point status effects.
            frame_phase=(static_cast<float>(static_cast<std::int32_t>(timer_44))*
                native_pi_56e0f0)/native_ten_56e734;
            auto* point=mesh->positions;
            auto* vertex=mesh->vertices;
            for (std::int32_t column=0;column<mesh->columns;++column) {
                for (std::int32_t row=0;row<mesh->rows;++row) {
                    Vector3 radial_offset=*point-center;
                    float distance=bullet_velocity_magnitude(radial_offset);
                    if (-(native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                        native_screen_half_2_56c8d0+
                        static_cast<float>(window_state.mesh_view_x(view_index))>point->x ||
                        point->x>((native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                        native_screen_half_2_56c8d0)+
                        static_cast<float>(window_state.mesh_view_x(view_index)) ||
                        static_cast<float>(window_state.mesh_view_y(view_index)-32)>point->y ||
                        point->y>native_screen_height_448_56d7c0+native_polygon_radius32+
                        static_cast<float>(window_state.mesh_view_y(view_index))) {
                        goto next_vertex;
                    }
                    if (distance<=mesh_radius) {
                        distance/=mesh_radius;
                        vertex->color=0xffffffffu;
                        if (native_progress_mesh_alpha_fade_start_08_573160<distance) {
                            vertex->channels.alpha=static_cast<std::uint8_t>(
                                static_cast<std::int32_t>(native_screen_alpha_max_56cd9c-
                                ((distance-native_progress_mesh_alpha_fade_start_08_573160)*
                                native_screen_alpha_max_56cd9c)/native_progress_mesh_alpha_fade_span_02_56fbf8));
                        }

                        if (timer_44.greater_than(progress_mesh_fade_start_frame)) {
                            vertex->channels.alpha=static_cast<std::uint8_t>(
                                (vertex->channels.alpha*(progress_mesh_lifetime_frames-
                                static_cast<std::int32_t>(timer_44)))/20);
                        }

                        wave=(native_pi_56e0f0*native_screen_half_2_56c8d0)*distance;
                        wave-=((static_cast<float>(static_cast<std::int32_t>(timer_44))*native_pi_56e0f0)/
                            native_screen_half_2_56c8d0)/static_cast<float>(native_progress_mesh_wave_period_60_56e048);
                        radial_offset.x=scalar_math::sine(static_cast<float>(wave))*
                            distance*native_progress_mesh_wave_amplitude_05_56e0ec*radial_offset.x;
                        radial_offset.y=scalar_math::sine(static_cast<float>(wave))*
                            distance*native_progress_mesh_wave_amplitude_05_56e0ec*radial_offset.y;
                        vertex->position+=radial_offset;

                        if (-(native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                            native_screen_half_2_56c8d0+
                            static_cast<float>(window_state.mesh_view_x(view_index))>vertex->position.x) {
                            vertex->position.x=-(native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                            native_screen_half_2_56c8d0+
                            static_cast<float>(window_state.mesh_view_x(view_index));
                        } else if (vertex->position.x>(native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                            native_screen_half_2_56c8d0+
                            static_cast<float>(window_state.mesh_view_x(view_index))) {
                            vertex->position.x=(native_screen_rect_inner_width_384_56cda4+native_polygon_radius32)/
                            native_screen_half_2_56c8d0+
                            static_cast<float>(window_state.mesh_view_x(view_index));
                        }

                        if (static_cast<float>(window_state.mesh_view_y(view_index)-32)>vertex->position.y) {
                            vertex->position.y=static_cast<float>(window_state.mesh_view_y(view_index))+
                            native_screen_negative_32_576360;
                        } else if (vertex->position.y>native_screen_height_448_56d7c0+native_polygon_radius32+
                            static_cast<float>(window_state.mesh_view_y(view_index))) {
                            vertex->position.y=native_screen_height_448_56d7c0+native_polygon_radius32+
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
            timer_44++;
        }
    }
}
}
