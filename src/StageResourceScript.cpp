#include "StageResource.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "Graphics.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

#include <cstdint>

namespace th20 {
// The typed instruction advance folds with the native primitive byte-stride
// helper at 0x00471160; it never dereferences the variable-length record.
const StageResourceInstructionHeader* advance_stage_instruction(
    const StageResourceInstructionHeader* instruction, std::int32_t size) {
    return reinterpret_cast<const StageResourceInstructionHeader*>(
        reinterpret_cast<const std::byte*>(instruction) + size);
}

extern const float native_zero_56e0e8;
extern const float native_pi_56e0f0;
extern const float native_one, native_two, native_six_56f00c;
extern const float native_0_01, native_origin_z, native_ten_56e734, native_eighty_56fa30;
extern const float native_stage_period_512, native_stage_period_1024;
extern const float native_stage_period_2048, native_stage_period_4800;
extern const float native_stage_period_2000, native_stage_period_800;
extern const float native_stage_offset_minus_10, native_stage_offset_minus_15;
extern const float native_stage_offset_minus_20, native_stage_offset_minus_30;
extern const float native_stage_offset_minus_40, native_stage_offset_minus_50;
extern const float native_stage_offset_70, native_stage_offset_200;
extern const float native_stage_offset_1200, native_stage_offset_110;
extern const float native_stage_offset_minus_512;

extern template void DiagnosticAllocator::release_referenced_object<RenderMesh>(RenderMesh* const&);

std::int32_t __fastcall StageBackgroundScriptState::execute_script() {
    const StageResourceInstructionHeader* instruction =
        advance_stage_instruction(owner->instructions, instruction_offset);
    while (instruction->time <= static_cast<std::int32_t>(timer)) {
        switch (instruction->opcode) {
        case 0:
            goto sample_camera;
        case 1:
            timer = instruction->arguments[1];
            instruction_offset = instruction->arguments[0];
            instruction = advance_stage_instruction(owner->instructions, instruction_offset);
            continue;
        case 2:
            camera.final_vector = camera.vector_00;
            camera.vector_00.x = instruction->real_arguments[0];
            camera.vector_00.y = instruction->real_arguments[1];
            camera.vector_00.z = instruction->real_arguments[2];
            camera.final_vector = camera.vector_00 - camera.final_vector;
            break;
        case 3:
            position_interpolation.set_duration(instruction->arguments[0]);
            position_interpolation.set_mode(instruction->arguments[1]);
            position_interpolation.set_start(camera.vector_00);
            position_interpolation.set_end(Vector3(instruction->real_arguments[2],
                instruction->real_arguments[3], instruction->real_arguments[4]));
            position_interpolation.reset_timer();
            break;
        case 4:
            camera.vector_0c.x = instruction->real_arguments[0];
            camera.vector_0c.y = instruction->real_arguments[1];
            camera.vector_0c.z = instruction->real_arguments[2];
            break;
        case 5:
            direction_interpolation.set_duration(instruction->arguments[0]);
            direction_interpolation.set_mode(instruction->arguments[1]);
            direction_interpolation.set_start(camera.vector_0c);
            direction_interpolation.set_end(Vector3(instruction->real_arguments[2],
                instruction->real_arguments[3], instruction->real_arguments[4]));
            direction_interpolation.reset_timer();
            break;
        case 6:
            camera.vector_18.x = instruction->real_arguments[0];
            camera.vector_18.y = instruction->real_arguments[1];
            camera.vector_18.z = instruction->real_arguments[2];
            break;
        case 18:
            up_interpolation.set_duration(instruction->arguments[0]);
            up_interpolation.set_mode(instruction->arguments[1]);
            up_interpolation.set_start(camera.vector_18);
            up_interpolation.set_end(Vector3(instruction->real_arguments[2],
                instruction->real_arguments[3], instruction->real_arguments[4]));
            up_interpolation.reset_timer();
            break;

        case 7:
            camera.field_of_view = instruction->real_arguments[0];
            break;
        case 21:
            fov_interpolation.set_duration(instruction->arguments[0]);
            fov_interpolation.set_mode(instruction->arguments[1]);
            fov_interpolation.set_start(camera.field_of_view);
            fov_interpolation.set_end(instruction->real_arguments[2]);
            fov_interpolation.reset_timer();
            break;
        case 8:
            camera.fog.packed = instruction->arguments[0];
            camera.fog.channels[0] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[0]);
            camera.fog.channels[1] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[1]);
            camera.fog.channels[2] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[2]);
            camera.fog.channels[3] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[3]);
            camera.fog.near_distance = instruction->real_arguments[1];
            camera.fog.far_distance = instruction->real_arguments[2];
            break;
        case 9: {
            FogValue target(instruction->real_arguments[3], instruction->real_arguments[4],
                static_cast<float>(instruction->byte_arguments[8]),
                static_cast<float>(instruction->byte_arguments[9]),
                static_cast<float>(instruction->byte_arguments[10]),
                static_cast<float>(instruction->byte_arguments[11]));
            set_fog(instruction->arguments[0], instruction->arguments[1], target);
            break;
        }
        case 10:
            position_interpolation.set_duration(instruction->arguments[0]);
            position_interpolation.set_mode(8);
            position_interpolation.set_start(camera.vector_00);
            position_interpolation.set_tangent_start(Vector3(instruction->real_arguments[2],
                instruction->real_arguments[3], instruction->real_arguments[4]));
            position_interpolation.set_end(Vector3(instruction->real_arguments[5],
                instruction->real_arguments[6], instruction->real_arguments[7]));
            position_interpolation.set_tangent_end(Vector3(instruction->real_arguments[8],
                instruction->real_arguments[9], instruction->real_arguments[10]));
            position_interpolation.reset_timer();
            break;
        case 11:
            direction_interpolation.set_duration(instruction->arguments[0]);
            direction_interpolation.set_mode(8);
            direction_interpolation.set_start(camera.vector_0c);
            direction_interpolation.set_tangent_start(Vector3(instruction->real_arguments[2],
                instruction->real_arguments[3], instruction->real_arguments[4]));
            direction_interpolation.set_end(Vector3(instruction->real_arguments[5],
                instruction->real_arguments[6], instruction->real_arguments[7]));
            direction_interpolation.set_tangent_end(Vector3(instruction->real_arguments[8],
                instruction->real_arguments[9], instruction->real_arguments[10]));
            direction_interpolation.reset_timer();
            break;

        case 12:
            camera_motion = instruction->byte_arguments[0];
            if (camera_motion == 0) {
                camera.vector_3c.x = 0.0f;
                camera.vector_3c.y = 0.0f;
                camera.vector_3c.z = 0.0f;
            }
            if (camera_motion != 6)
                motion_timer = 0;
            else
                secondary_motion_timer = 0;
            if (camera_motion == 2)
                motion_timer = 512;
            break;
        case 13:
            process_graphics.clear_color = instruction->arguments[0];
            break;
        case 14:
            if (instruction->arguments[1] >= 0) {
                animations[instruction->arguments[0]].release_resources();
                owner->animation_file_value->bind_animation(
                    &animations[instruction->arguments[0]], instruction->arguments[1]);
            } else if (instruction->arguments[1] == -2) {
                animations[instruction->arguments[0]].clear_flag_02();
            } else if (instruction->arguments[1] == -1) {
                animations[instruction->arguments[0]].stop();
            }
            fields_3294[instruction->arguments[0]] = instruction->arguments[2];
            break;
        case 17:
            mesh_mode = instruction->arguments[0];
            for (std::int32_t index = 0; index < 2; ++index) {
                process_allocator->release_referenced_object(
                    reinterpret_cast<RenderMesh* const&>(scalars.mesh_addresses[index]));
                scalars.mesh_addresses[index] = 0;
                scalars.mesh_half_height[index] = 112.0f;
                scalars.mesh_half_width[index] = 192.0f;
                scalars.mesh_color[index] = 0xffffffffu;
                mesh_phase_x[index] = 0.0f;
                mesh_phase_y[index] = 0.0f;
                mesh_timers[index] = 0;
                current_animation_pool->select_view(index);
                if (scalars.mesh_half_height[index] > native_zero_56e0e8) {
                    if (mesh_mode == 1)
                        scalars.mesh_addresses[index] = reinterpret_cast<std::uintptr_t>(
                            process_allocator->allocate_object<RenderMesh, int, int, int, int>(
                                R"(D:\cygwin\home\zun\prog\th20\src\game\background.cpp:1029 RenderMeshInf)",
                                17, 7, 0, index));
                    else
                        scalars.mesh_addresses[index] = reinterpret_cast<std::uintptr_t>(
                            process_allocator->allocate_object<RenderMesh, int, int, int, int>(
                                R"(D:\cygwin\home\zun\prog\th20\src\game\background.cpp:1031 RenderMeshInf)",
                                17, 17, 0, index));
                }
            }
            break;
        case 20:
            scalars.cull_distance_squared = instruction->real_arguments[0] * instruction->real_arguments[0];
            break;
        case 19:
            owner->interrupt_animations(instruction->arguments[0] + 7);
            break;
        case 22:
            process_stage_resource->set_primary_rotation_flag(instruction->arguments[0]);
            break;
        }
        instruction_offset += static_cast<std::int32_t>(instruction->size);
        instruction = advance_stage_instruction(owner->instructions, instruction_offset);
    }
    timer++;

sample_camera:
    if (direction_interpolation.duration_value())
        camera.vector_0c = direction_interpolation.sample();
    if (position_interpolation.duration_value())
        camera.vector_00 = position_interpolation.sample();
    if (fog_interpolation.duration_value())
        camera.fog = fog_interpolation.sample();
    if (up_interpolation.duration_value())
        camera.vector_18 = up_interpolation.sample();
    if (fov_interpolation.duration_value())
        camera.field_of_view = fov_interpolation.sample();

    if (camera_motion != 0) {
        switch (camera_motion) {
        case 1: {
            float amplitude = motion_timer.at_least(512) ? native_one :
                motion_timer.fraction() / native_stage_period_512;
            float angle = normalize_angle(motion_timer.fraction() * native_pi_56e0f0 *
                native_two / native_stage_period_1024);
            camera.vector_3c.x = scalar_math::sine(angle) * native_stage_offset_minus_10 * amplitude;
            camera.vector_3c.z = scalar_math::sine(normalize_angle(angle * native_two)) *
                native_stage_offset_minus_10 * amplitude;
            camera.vector_18.x = -scalar_math::sine(angle) * native_0_01 * amplitude;
            camera.vector_48.x = -camera.vector_3c.x / native_two;
            camera.vector_48.z = -camera.vector_3c.z / native_two;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case 2: {
            float angle = normalize_angle(motion_timer.fraction() * native_pi_56e0f0 *
                native_two / (native_stage_period_512 * native_six_56f00c));
            camera.vector_18.x = -scalar_math::sine(angle) * native_one;
            camera.vector_18.z = scalar_math::cosine(angle) * native_one;
            motion_timer++;
            if (motion_timer.at_least(3072))
                motion_timer = 0;
            break;
        }
        case 3: {
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                native_pi_56e0f0 * native_two / native_stage_period_1024);
            float amplitude = motion_timer.at_least(1024) ? native_eighty_56fa30 :
                motion_timer.fraction() * native_eighty_56fa30 / native_stage_period_1024;
            camera.vector_3c.x = scalar_math::sine(angle) * amplitude;
            camera.vector_3c.y = 0.0f;
            camera.vector_3c.z = 0.0f;
            camera.vector_48.x = -camera.vector_3c.x / native_ten_56e734;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case 5: {
            float amplitude = native_one;
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                native_pi_56e0f0 * native_two / native_stage_period_1024);
            if (motion_timer.less_than(512))
                amplitude = motion_timer.fraction() / native_stage_period_512;
            camera.vector_3c.z = scalar_math::sine(angle) * native_stage_offset_minus_50 * amplitude;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case 6: {
            float angle = normalize_angle(static_cast<float>(motion_timer % 1024) *
                native_pi_56e0f0 * native_two / native_stage_period_1024);
            float amplitude = secondary_motion_timer.at_least(512) ? 0.0f :
                (native_one - secondary_motion_timer.fraction() / native_stage_period_512) *
                native_eighty_56fa30;
            camera.vector_3c.x = scalar_math::sine(angle) * amplitude;
            camera.vector_3c.y = 0.0f;
            camera.vector_3c.z = 0.0f;
            camera.vector_48.x = -camera.vector_3c.x / native_ten_56e734;
            motion_timer++;
            secondary_motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 1024;
            break;
        }
        case 4: {
            float angle = normalize_angle(motion_timer.fraction() * native_pi_56e0f0 *
                native_two / (native_stage_period_512 * native_six_56f00c));
            camera.vector_18.x = -scalar_math::sine(angle) * native_one;
            camera.vector_18.z = -scalar_math::cosine(angle) * native_one;
            motion_timer++;
            if (motion_timer.at_least(3072))
                motion_timer = 0;
            break;
        }
        case 11: {
            float angle = motion_timer.fraction() * native_pi_56e0f0 * native_two /
                native_stage_period_2048 - native_pi_56e0f0;
            camera.vector_3c.x = scalar_math::sine(angle) * native_stage_offset_70;
            camera.vector_3c.z = scalar_math::sine(normalize_angle(angle * native_two)) *
                native_stage_offset_200;
            camera.vector_18.x = -scalar_math::sine(angle) * native_origin_z;
            motion_timer++;
            if (motion_timer.at_least(2048))
                motion_timer = 0;
            break;
        }
        case 12: {
            float angle = motion_timer.fraction() * native_pi_56e0f0 * native_two /
                native_stage_period_1024 - native_pi_56e0f0;
            camera.vector_3c.x = scalar_math::sine(angle) * native_stage_offset_minus_50;
            camera.vector_18.x = -scalar_math::sine(angle) * native_origin_z;
            motion_timer++;
            if (motion_timer.at_least(1024))
                motion_timer = 0;
            break;
        }
        case 13: {
            float angle = motion_timer.fraction() * native_pi_56e0f0 * native_two /
                native_stage_period_512 - native_pi_56e0f0;
            camera.vector_3c.x = scalar_math::sine(angle) * native_stage_offset_minus_15;
            camera.vector_18.x = -scalar_math::sine(angle) * native_0_01;
            motion_timer++;
            if (motion_timer.at_least(512))
                motion_timer = 0;
            break;
        }
        case 7: {
            float angle = normalize_angle(motion_timer.fraction() * native_pi_56e0f0 *
                native_two / native_stage_period_4800);
            camera.vector_3c.x = scalar_math::sine(angle) * native_stage_offset_1200;
            camera.vector_3c.y = -scalar_math::cosine(angle) * native_stage_offset_1200;
            camera.vector_3c.z = scalar_math::cosine(angle) * native_stage_offset_minus_40;
            camera.vector_48.x = scalar_math::sine(angle) * native_stage_offset_minus_512;
            camera.vector_48.y = -scalar_math::cosine(angle) * native_stage_offset_minus_512;
            camera.vector_48.z = scalar_math::cosine(normalize_angle(angle * native_two)) *
                native_stage_offset_110 + 100.0f;
            motion_timer++;
            if (motion_timer.at_least(4800))
                motion_timer = 0;
            break;
        }
        case 8: {
            Angle angle;
            angle = motion_timer.fraction() * native_pi_56e0f0 * native_two /
                native_stage_period_800 - native_pi_56e0f0;
            camera.vector_3c.x = scalar_math::sine(static_cast<float>(angle)) * native_stage_offset_minus_30;
            camera.vector_3c.y = scalar_math::sine(static_cast<float>(angle)) * native_stage_offset_minus_15;
            camera.vector_3c.z = scalar_math::sine(static_cast<float>(angle)) * native_stage_offset_minus_20;
            camera.vector_18.x = -scalar_math::sine(static_cast<float>(angle)) * native_origin_z;
            motion_timer++;
            if (motion_timer.at_least(800))
                motion_timer = 0;
            break;
        }
        case 9: {
            Angle angle;
            angle = motion_timer.fraction() * native_pi_56e0f0 * native_two /
                native_stage_period_2000;
            if (static_cast<float>(angle) >= native_pi_56e0f0)
                angle -= native_pi_56e0f0 * native_two;
            camera.vector_3c.x = scalar_math::sine(static_cast<float>(angle)) * 5.0f;
            camera.vector_3c.y = scalar_math::sine(static_cast<float>(angle)) * native_stage_offset_minus_15;
            camera.vector_18.x = -scalar_math::sine(static_cast<float>(angle)) * native_one;
            camera.vector_18.y = scalar_math::cosine(static_cast<float>(angle)) * native_one;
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
