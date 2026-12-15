#include "StageResource.hpp"
#include "StageResourceCursor.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "Graphics.hpp"
#include "RenderMesh.hpp"
#include "ScalarMath.hpp"

#include <cstdint>

namespace th20 {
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

extern template void DiagnosticAllocator::release_referenced_object<RenderMeshInf>(RenderMeshInf* const&);

std::int32_t __fastcall StageBackgroundScriptState::execute_script() {
    const StageResourceInstructionHeader* instruction =
        advance_stage_record(owner->instructions, instruction_offset);
    while (instruction->time <= static_cast<std::int32_t>(timer)) {
        switch (instruction->opcode) {
        case 15: break;
        case 16: break;
        case 0:
            goto sample_camera;
        case 1:
            timer = static_cast<const StageResourceInstruction<2>*>(instruction)->operands[1].integer;
            instruction_offset = static_cast<const StageResourceInstruction<2>*>(instruction)->operands[0].integer;
            instruction = advance_stage_record(owner->instructions, instruction_offset);
            continue;
        case 2:
            camera.final_vector = camera.vector_00;
            camera.vector_00.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.vector_00.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.vector_00.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            camera.final_vector = camera.vector_00 - camera.final_vector;
            break;
        case 3:
            position_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            position_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            position_interpolation.set_start(camera.vector_00);
            position_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            position_interpolation.reset_timer();
            break;
        case 4:
            camera.vector_0c.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.vector_0c.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.vector_0c.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case 5:
            direction_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            direction_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            direction_interpolation.set_start(camera.vector_0c);
            direction_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            direction_interpolation.reset_timer();
            break;
        case 6:
            camera.vector_18.x = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].real;
            camera.vector_18.y = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.vector_18.z = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case 18:
            up_interpolation.set_duration(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer);
            up_interpolation.set_mode(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer);
            up_interpolation.set_start(camera.vector_18);
            up_interpolation.set_end({static_cast<const StageResourceInstruction<5>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real});
            up_interpolation.reset_timer();
            break;

        case 7:
            camera.field_of_view = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real;
            break;
        case 21:
            fov_interpolation.set_duration(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer);
            fov_interpolation.set_mode(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer);
            fov_interpolation.set_start(camera.field_of_view);
            fov_interpolation.set_end(static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real);
            fov_interpolation.reset_timer();
            break;
        case 8:
            camera.fog.packed = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer;
            camera.fog.channels[0] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[0]);
            camera.fog.channels[1] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[1]);
            camera.fog.channels[2] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[2]);
            camera.fog.channels[3] = static_cast<float>(reinterpret_cast<const std::uint8_t*>(&camera.fog.packed)[3]);
            camera.fog.near_distance = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].real;
            camera.fog.far_distance = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].real;
            break;
        case 9: {
            FogValue target(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[4].real,
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[8]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[9]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[10]),
                static_cast<float>(reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<5>*>(instruction)->operands)[11]));
            set_fog(static_cast<const StageResourceInstruction<5>*>(instruction)->operands[0].integer, static_cast<const StageResourceInstruction<5>*>(instruction)->operands[1].integer, target);
            break;
        }
        case 10:
            position_interpolation.set_duration(static_cast<const StageResourceInstruction<11>*>(instruction)->operands[0].integer);
            position_interpolation.set_mode(8);
            position_interpolation.set_start(camera.vector_00);
            position_interpolation.set_tangent_start({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[4].real});
            position_interpolation.set_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[5].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[6].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[7].real});
            position_interpolation.set_tangent_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[8].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[9].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[10].real});
            position_interpolation.reset_timer();
            break;
        case 11:
            direction_interpolation.set_duration(static_cast<const StageResourceInstruction<11>*>(instruction)->operands[0].integer);
            direction_interpolation.set_mode(8);
            direction_interpolation.set_start(camera.vector_0c);
            direction_interpolation.set_tangent_start({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[2].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[3].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[4].real});
            direction_interpolation.set_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[5].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[6].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[7].real});
            direction_interpolation.set_tangent_end({static_cast<const StageResourceInstruction<11>*>(instruction)->operands[8].real,
                static_cast<const StageResourceInstruction<11>*>(instruction)->operands[9].real, static_cast<const StageResourceInstruction<11>*>(instruction)->operands[10].real});
            direction_interpolation.reset_timer();
            break;

        case 12:
            camera_motion = reinterpret_cast<const std::uint8_t*>(&static_cast<const StageResourceInstruction<1>*>(instruction)->operands)[0];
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
            process_graphics.clear_color = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer;
            break;
        case 14:
            if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer >= 0) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].release_resources();
                owner->animation_file_value->bind_animation(
                    &animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer], static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer);
            } else if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer == -2) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].clear_flag_02();
            } else if (static_cast<const StageResourceInstruction<3>*>(instruction)->operands[1].integer == -1) {
                animations[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer].stop();
            }
            scalars.inline_animation_layers[static_cast<const StageResourceInstruction<3>*>(instruction)->operands[0].integer] = static_cast<const StageResourceInstruction<3>*>(instruction)->operands[2].integer;
            break;
        case 17:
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
                if (scalars.mesh_half_height[index] > native_zero_56e0e8) {
                    if (mesh_mode == 1)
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
        case 20:
            scalars.cull_distance_squared = static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real * static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].real;
            break;
        case 19:
            owner->interrupt_animations(static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer + 7);
            break;
        case 22:
            process_stage_resource->set_primary_rotation_flag(static_cast<const StageResourceInstruction<1>*>(instruction)->operands[0].integer);
            break;
        }
        instruction_offset += static_cast<std::int32_t>(instruction->size);
        instruction = advance_stage_record(owner->instructions, instruction_offset);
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
