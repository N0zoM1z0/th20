#include "AnimationProtocol.hpp"
#include "StageScriptProtocol.hpp"
#include "FloatConstants.hpp"
#include "StageResource.hpp"
#include "StageResourceCursor.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "Graphics.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

#include <cstdint>

namespace th20 {

extern template void DiagnosticAllocator::release_referenced_object<RenderMeshInf>(RenderMeshInf* const&);

std::int32_t __fastcall StageBackgroundScriptState::execute_script() {
    const StageResourceInstructionHeader* instruction =
        advance_stage_record(owner->instructions, instruction_offset);
    while (instruction->time <= static_cast<std::int32_t>(timer)) {
        switch (instruction->opcode) {
        case std_opcode::no_operation: break;
        case std_opcode::interrupt_label: break;
        case std_opcode::stop:
            goto sample_camera;
        case std_opcode::jump:
            timer = static_cast<const StageResourceInstruction<2>*>(instruction)->operands[1].integer;
            instruction_offset = static_cast<const StageResourceInstruction<2>*>(instruction)->operands[0].integer;
            instruction = advance_stage_record(owner->instructions, instruction_offset);
            continue;
        case std_opcode::set_camera_position:
            camera.final_vector = camera.position;
            camera.position.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.position.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.position.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            camera.final_vector = camera.position - camera.final_vector;
            break;
        case std_opcode::interpolate_camera_position:
            position_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            position_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            position_interpolation.set_start(camera.position);
            position_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            position_interpolation.reset_timer();
            break;
        case std_opcode::set_camera_facing:
            camera.facing.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.facing.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.facing.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case std_opcode::interpolate_camera_facing:
            direction_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            direction_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            direction_interpolation.set_start(camera.facing);
            direction_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            direction_interpolation.reset_timer();
            break;
        case std_opcode::set_camera_up:
            camera.up.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.up.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.up.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case std_opcode::interpolate_camera_up:
            up_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            up_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            up_interpolation.set_start(camera.up);
            up_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            up_interpolation.reset_timer();
            break;

        case std_opcode::set_field_of_view:
            camera.field_of_view = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real;
            break;
        case std_opcode::interpolate_field_of_view:
            fov_interpolation.set_duration(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer);
            fov_interpolation.set_mode(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer);
            fov_interpolation.set_start(camera.field_of_view);
            fov_interpolation.set_end(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real);
            fov_interpolation.reset_timer();
            break;
        case std_opcode::set_fog:
            camera.fog.packed = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer;
            camera.fog.channels[0] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[0]);
            camera.fog.channels[1] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[1]);
            camera.fog.channels[2] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[2]);
            camera.fog.channels[3] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[3]);
            camera.fog.near_distance = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.fog.far_distance = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case std_opcode::interpolate_fog: {
            FogValue target(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real,
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[8]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[9]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[10]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[11]));
            set_fog(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer, target);
            break;
        }
        case std_opcode::camera_position_bezier:
            position_interpolation.set_duration(static_cast<const StageResourceInstruction<11>*>(instruction)->operands[0].integer);
            position_interpolation.set_mode(easing_mode::hermite);
            position_interpolation.set_start(camera.position);
            position_interpolation.set_tangent_start({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[4].real});
            position_interpolation.set_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[5].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[6].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[7].real});
            position_interpolation.set_tangent_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[8].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[9].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[10].real});
            position_interpolation.reset_timer();
            break;
        case std_opcode::camera_facing_bezier:
            direction_interpolation.set_duration(static_cast<const StageResourceInstruction<11>*>(instruction)->operands[0].integer);
            direction_interpolation.set_mode(easing_mode::hermite);
            direction_interpolation.set_start(camera.facing);
            direction_interpolation.set_tangent_start({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[4].real});
            direction_interpolation.set_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[5].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[6].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[7].real});
            direction_interpolation.set_tangent_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[8].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[9].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[10].real});
            direction_interpolation.reset_timer();
            break;

        case std_opcode::set_camera_motion:
            camera_motion = reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<1>*>(instruction)->operands)[0];
            if (camera_motion == std_camera_motion::none) {
                camera.position_offset.x = 0.0f;
                camera.position_offset.y = 0.0f;
                camera.position_offset.z = 0.0f;
            }
            if (camera_motion != std_camera_motion::lateral_sway_ramp_out)
                motion_timer = 0;
            else
                secondary_motion_timer = 0;
            if (camera_motion == std_camera_motion::spin_up_vector)
                motion_timer = 512;
            break;
        case std_opcode::set_clear_color:
            process_graphics.clear_color = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer;
            break;
        case std_opcode::set_animation_slot:
            if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer >= 0) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].release_resources();
                owner->animation_file_value->bind_animation(
                    &animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer], static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer);
            } else if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer == -2) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].hide();
            } else if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer == -1) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].stop();
            }
            scalars.inline_animation_layers[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer] = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].integer;
            break;
        case std_opcode::set_distortion_mesh:
            mesh_mode = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer;
            for (std::int32_t index = 0; index < 2; ++index) {
                process_allocator->release_referenced_object(
                    scalars.meshes[index]);
                scalars.meshes[index] = nullptr;
                scalars.mesh_half_height[index] = 112.0f;
                scalars.mesh_half_width[index] = 192.0f;
                scalars.mesh_color[index] = 0xffffffffu;
                mesh_phase_x[index] = 0.0f;
                mesh_phase_y[index] = 0.0f;
                mesh_timers[index] = 0;
                current_animation_pool->select_view(index);
                if (scalars.mesh_half_height[index] > constants::zero) {
                    if (mesh_mode == std_distortion_mesh::wave_band)
                        scalars.meshes[index] =
                            process_allocator->allocate_object<RenderMeshInf, int, int, int, int>(
                                R"(D:\cygwin\home\zun\prog\th20\src\game\background.cpp:1029 RenderMeshInf)",
                                17, 7, 0, index);
                    else
                        scalars.meshes[index] =
                            process_allocator->allocate_object<RenderMeshInf, int, int, int, int>(
                                R"(D:\cygwin\home\zun\prog\th20\src\game\background.cpp:1031 RenderMeshInf)",
                                17, 17, 0, index);
                }
            }
            break;
        case std_opcode::set_draw_distance:
            scalars.cull_distance_squared = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real * static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real;
            break;
        case std_opcode::interrupt_animations:
            owner->interrupt_animations(static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer + 7);
            break;
        case std_opcode::set_primary_rotation:
            process_stage_resource->set_primary_rotation_flag(static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer);
            break;
        }
        instruction_offset += static_cast<std::int32_t>(instruction->size);
        instruction = advance_stage_record(owner->instructions, instruction_offset);
    }
    timer++;

sample_camera:
    if (direction_interpolation.duration_value())
        camera.facing = direction_interpolation.sample();
    if (position_interpolation.duration_value())
        camera.position = position_interpolation.sample();
    if (fog_interpolation.duration_value())
        camera.fog = fog_interpolation.sample();
    if (up_interpolation.duration_value())
        camera.up = up_interpolation.sample();
    if (fov_interpolation.duration_value())
        camera.field_of_view = fov_interpolation.sample();

    if (camera_motion != std_camera_motion::none) {
        switch (camera_motion) {
        case std_camera_motion::figure_eight_sway: {
            float amplitude = motion_timer.at_least(512) ? constants::one :
                motion_timer.fraction() / constants::five_hundred_twelve;
            float angle = normalize_angle(motion_timer.fraction() * constants::pi *
                constants::two / constants::one_thousand_twenty_four);
            camera.position_offset.x = scalar_math::sine(angle) * constants::negative_ten * amplitude;
            camera.position_offset.z = scalar_math::sine(normalize_angle(angle * constants::two)) *
                constants::negative_ten * amplitude;
            camera.up.x = -scalar_math::sine(angle) * constants::one_hundredth * amplitude;
            camera.facing_offset.x = -camera.position_offset.x / constants::two;
            camera.facing_offset.z = -camera.position_offset.z / constants::two;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case std_camera_motion::spin_up_vector: {
            float angle = normalize_angle(motion_timer.fraction() * constants::pi *
                constants::two / (constants::five_hundred_twelve * constants::six));
            camera.up.x = -scalar_math::sine(angle) * constants::one;
            camera.up.z = scalar_math::cosine(angle) * constants::one;
            motion_timer++;
            if (motion_timer.at_least(3072))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::lateral_sway_ramp_in: {
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                constants::pi * constants::two / constants::one_thousand_twenty_four);
            float amplitude = motion_timer.at_least(1024) ? constants::eighty :
                motion_timer.fraction() * constants::eighty / constants::one_thousand_twenty_four;
            camera.position_offset.x = scalar_math::sine(angle) * amplitude;
            camera.position_offset.y = 0.0f;
            camera.position_offset.z = 0.0f;
            camera.facing_offset.x = -camera.position_offset.x / constants::ten;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case std_camera_motion::depth_bob: {
            float amplitude = constants::one;
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                constants::pi * constants::two / constants::one_thousand_twenty_four);
            if (motion_timer.less_than(512))
                amplitude = motion_timer.fraction() / constants::five_hundred_twelve;
            camera.position_offset.z = scalar_math::sine(angle) * constants::negative_fifty * amplitude;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case std_camera_motion::lateral_sway_ramp_out: {
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                constants::pi * constants::two / constants::one_thousand_twenty_four);
            float amplitude = secondary_motion_timer.at_least(512) ? 0.0f :
                (constants::one - secondary_motion_timer.fraction() / constants::five_hundred_twelve) *
                constants::eighty;
            camera.position_offset.x = scalar_math::sine(angle) * amplitude;
            camera.position_offset.y = 0.0f;
            camera.position_offset.z = 0.0f;
            camera.facing_offset.x = -camera.position_offset.x / constants::ten;
            motion_timer++;
            secondary_motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case std_camera_motion::spin_up_vector_inverted: {
            float angle = normalize_angle(motion_timer.fraction() * constants::pi *
                constants::two / (constants::five_hundred_twelve * constants::six));
            camera.up.x = -scalar_math::sine(angle) * constants::one;
            camera.up.z = -scalar_math::cosine(angle) * constants::one;
            motion_timer++;
            if (motion_timer.at_least(3072))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::wide_figure_eight: {
            float angle = motion_timer.fraction() * constants::pi * constants::two /
                constants::two_thousand_forty_eight - constants::pi;
            camera.position_offset.x = scalar_math::sine(angle) * constants::seventy;
            camera.position_offset.z = scalar_math::sine(normalize_angle(angle * constants::two)) *
                constants::two_hundred;
            camera.up.x = -scalar_math::sine(angle) * constants::one_tenth;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::lateral_roll_sway: {
            float angle = motion_timer.fraction() * constants::pi * constants::two /
                constants::one_thousand_twenty_four - constants::pi;
            camera.position_offset.x = scalar_math::sine(angle) * constants::negative_fifty;
            camera.up.x = -scalar_math::sine(angle) * constants::one_tenth;
            motion_timer++;
            if (motion_timer.at_least(1024))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::small_lateral_roll_sway: {
            float angle = motion_timer.fraction() * constants::pi * constants::two /
                constants::five_hundred_twelve - constants::pi;
            camera.position_offset.x = scalar_math::sine(angle) * constants::negative_fifteen;
            camera.up.x = -scalar_math::sine(angle) * constants::one_hundredth;
            motion_timer++;
            if (motion_timer.at_least(512))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::wide_orbit: {
            float angle = normalize_angle(motion_timer.fraction() * constants::pi *
                constants::two / constants::four_thousand_eight_hundred);
            camera.position_offset.x = scalar_math::sine(angle) * constants::one_thousand_two_hundred;
            camera.position_offset.y = -scalar_math::cosine(angle) * constants::one_thousand_two_hundred;
            camera.position_offset.z = scalar_math::cosine(angle) * constants::negative_forty;
            camera.facing_offset.x = scalar_math::sine(angle) * constants::negative_five_hundred_twelve;
            camera.facing_offset.y = -scalar_math::cosine(angle) * constants::negative_five_hundred_twelve;
            camera.facing_offset.z = scalar_math::cosine(normalize_angle(angle * constants::two)) *
                constants::one_hundred_ten + 100.0f;
            motion_timer++;
            if (motion_timer.at_least(4800))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::diagonal_sway: {
            Angle angle;
            angle = motion_timer.fraction() * constants::pi * constants::two /
                constants::eight_hundred - constants::pi;
            camera.position_offset.x = scalar_math::sine(static_cast<float>(angle)) * constants::negative_thirty;
            camera.position_offset.y = scalar_math::sine(static_cast<float>(angle)) * constants::negative_fifteen;
            camera.position_offset.z = scalar_math::sine(static_cast<float>(angle)) * constants::negative_twenty;
            camera.up.x = -scalar_math::sine(static_cast<float>(angle)) * constants::one_tenth;
            motion_timer++;
            if (motion_timer.at_least(800))
                motion_timer = 0;
            break;
        }
        case std_camera_motion::rolling_sway: {
            Angle angle;
            angle = motion_timer.fraction() * constants::pi * constants::two /
                constants::two_thousand;
            if (static_cast<float>(angle) >= constants::pi)
                angle -= constants::pi * constants::two;
            camera.position_offset.x = scalar_math::sine(static_cast<float>(angle)) * 5.0f;
            camera.position_offset.y = scalar_math::sine(static_cast<float>(angle)) * constants::negative_fifteen;
            camera.up.x = -scalar_math::sine(static_cast<float>(angle)) * constants::one;
            camera.up.y = scalar_math::cosine(static_cast<float>(angle)) * constants::one;
            motion_timer++;
            if (motion_timer.at_least(2000))
                motion_timer = 0;
            break;
        }
        }
    }
    return 0;
}

} // namespace th20
