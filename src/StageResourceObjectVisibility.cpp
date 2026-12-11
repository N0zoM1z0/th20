#include "StageResource.hpp"
#include "StageResourceObjectVisibility.hpp"

#include <d3dx9math.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace th20 {

extern const float native_zero_56e0e8;
extern const float native_one;
extern const float native_cull_screen_width_56cdac;
extern const float native_cull_screen_height_56cda8;
extern const float native_eight_56d7bc;

namespace {

Matrix4 multiply(const Matrix4& left, const Matrix4& right) {
    Matrix4 result{};
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            result.elements[row][column] =
                left.elements[row][0] * right.elements[0][column] +
                left.elements[row][1] * right.elements[1][column] +
                left.elements[row][2] * right.elements[2][column] +
                left.elements[row][3] * right.elements[3][column];
        }
    }
    return result;
}

} // namespace

Vector3* project_culling_vertices(Vector3* output, std::uint32_t output_stride,
                                  const Vector3* input, std::uint32_t input_stride,
                                  const NativeViewport& viewport,
                                  const Matrix4& projection, const Matrix4& view,
                                  const Matrix4& world, std::uint32_t count) {
    const Matrix4 world_view = multiply(world, view);
    const Matrix4 world_view_projection = multiply(world_view, projection);
    auto* output_bytes = reinterpret_cast<std::uint8_t*>(output);
    const auto* input_bytes = reinterpret_cast<const std::uint8_t*>(input);
    const float half_width = static_cast<float>(viewport.width) * 0.5f;
    const float half_height = static_cast<float>(viewport.height) * 0.5f;
    const float depth_range = viewport.max_z - viewport.min_z;

    for (std::uint32_t index = 0; index < count; ++index) {
        Vector3 point;
        std::memcpy(&point, input_bytes + index * input_stride, sizeof(point));
        const auto& m = world_view_projection.elements;
        const float clip_x = point.x * m[0][0] + point.y * m[1][0] +
                             point.z * m[2][0] + m[3][0];
        const float clip_y = point.x * m[0][1] + point.y * m[1][1] +
                             point.z * m[2][1] + m[3][1];
        const float clip_z = point.x * m[0][2] + point.y * m[1][2] +
                             point.z * m[2][2] + m[3][2];
        const float clip_w = point.x * m[0][3] + point.y * m[1][3] +
                             point.z * m[2][3] + m[3][3];
        const float reciprocal_w = 1.0f / clip_w;
        Vector3 projected{
            static_cast<float>(viewport.x) + (1.0f + clip_x * reciprocal_w) * half_width,
            static_cast<float>(viewport.y) + (1.0f - clip_y * reciprocal_w) * half_height,
            viewport.min_z + clip_z * reciprocal_w * depth_range};
        std::memcpy(output_bytes + index * output_stride, &projected, sizeof(projected));
    }
    return output;
}


// The native world matrix is initialized from a shared identity value.
extern const D3DMATRIX native_stage_world_identity = {.m = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f}
}};
extern const float native_two;
float __cdecl animation_depth_squared(const Vector3& delta);

std::int32_t StageResourceObjectRecord::is_outside_viewport(
    const Vector3& instance_offset, float max_distance_squared,
    const ViewportState& viewport) const {
    Vector3 corners[16];
    Vector3 half_extent;
    Vector3 projected[16];
    Matrix4 world;

    corners[0] = parameters.bounds_center + instance_offset;
    corners[0] = corners[0] - (viewport.vector_00 + viewport.vector_3c);
    if (animation_depth_squared(corners[0]) > max_distance_squared)
        return 1;
    if (parameters.projected_bounds_bypass != 0)
        return 0;

    half_extent = parameters.bounds_extent / native_two;
    corners[0].x = parameters.bounds_center.x + half_extent.x;
    corners[0].y = parameters.bounds_center.y + half_extent.y;
    corners[0].z = parameters.bounds_center.z + half_extent.z;
    corners[1].x = parameters.bounds_center.x + half_extent.x;
    corners[1].y = parameters.bounds_center.y + half_extent.y;
    corners[1].z = parameters.bounds_center.z - half_extent.z;
    corners[2].x = parameters.bounds_center.x + half_extent.x;
    corners[2].y = parameters.bounds_center.y - half_extent.y;
    corners[2].z = parameters.bounds_center.z + half_extent.z;
    corners[3].x = parameters.bounds_center.x + half_extent.x;
    corners[3].y = parameters.bounds_center.y - half_extent.y;
    corners[3].z = parameters.bounds_center.z - half_extent.z;
    corners[4].x = parameters.bounds_center.x - half_extent.x;
    corners[4].y = parameters.bounds_center.y + half_extent.y;
    corners[4].z = parameters.bounds_center.z + half_extent.z;
    corners[5].x = parameters.bounds_center.x - half_extent.x;
    corners[5].y = parameters.bounds_center.y + half_extent.y;
    corners[5].z = parameters.bounds_center.z - half_extent.z;
    corners[6].x = parameters.bounds_center.x - half_extent.x;
    corners[6].y = parameters.bounds_center.y - half_extent.y;
    corners[6].z = parameters.bounds_center.z + half_extent.z;
    corners[7].x = parameters.bounds_center.x - half_extent.x;
    corners[7].y = parameters.bounds_center.y - half_extent.y;
    corners[7].z = parameters.bounds_center.z - half_extent.z;
    corners[8].x = parameters.bounds_center.x;
    corners[8].y = parameters.bounds_center.y - half_extent.y;
    corners[8].z = parameters.bounds_center.z - half_extent.z;
    corners[9].x = parameters.bounds_center.x;
    corners[9].y = parameters.bounds_center.y + half_extent.y;
    corners[9].z = parameters.bounds_center.z - half_extent.z;
    corners[10].x = parameters.bounds_center.x;
    corners[10].y = parameters.bounds_center.y - half_extent.y;
    corners[10].z = parameters.bounds_center.z + half_extent.z;
    corners[11].x = parameters.bounds_center.x;
    corners[11].y = parameters.bounds_center.y + half_extent.y;
    corners[11].z = parameters.bounds_center.z + half_extent.z;
    corners[12].x = parameters.bounds_center.x;
    corners[12].y = parameters.bounds_center.y - half_extent.y;
    corners[12].z = parameters.bounds_center.z;
    corners[13].x = parameters.bounds_center.x;
    corners[13].y = parameters.bounds_center.y + half_extent.y;
    corners[13].z = parameters.bounds_center.z;
    corners[14].x = parameters.bounds_center.x;
    corners[14].y = parameters.bounds_center.y - half_extent.y;
    corners[14].z = parameters.bounds_center.z - half_extent.z / native_two;
    corners[15].x = parameters.bounds_center.x;
    corners[15].y = parameters.bounds_center.y + half_extent.y;
    corners[15].z = half_extent.z / native_two + parameters.bounds_center.z;

    world = *reinterpret_cast<const Matrix4*>(&native_stage_world_identity);
    D3DXMatrixTranslation(reinterpret_cast<D3DXMATRIX*>(&world),
        instance_offset.x, instance_offset.y, instance_offset.z);
    D3DXVec3ProjectArray(reinterpret_cast<D3DXVECTOR3*>(projected), sizeof(Vector3),
        reinterpret_cast<const D3DXVECTOR3*>(corners), sizeof(Vector3),
        reinterpret_cast<const D3DVIEWPORT9*>(&viewport.viewport),
        reinterpret_cast<const D3DXMATRIX*>(&viewport.projection),
        reinterpret_cast<const D3DXMATRIX*>(&viewport.view),
        reinterpret_cast<const D3DXMATRIX*>(&world), 16);

    float minimum_x = 0.0f + native_cull_screen_width_56cdac + native_eight_56d7bc + static_cast<float>(viewport.viewport.x);
    float minimum_y = 0.0f + native_cull_screen_height_56cda8 + native_eight_56d7bc + static_cast<float>(viewport.viewport.y);
    float maximum_x = 0.0f - native_eight_56d7bc + static_cast<float>(viewport.viewport.x);
    float maximum_y = 0.0f - native_eight_56d7bc + static_cast<float>(viewport.viewport.y);

    for (std::uint32_t index = 0; index < 16; ++index) {
        if (projected[index].z >= native_zero_56e0e8 && native_one >= projected[index].z) {
            if (minimum_x > projected[index].x)
                minimum_x = projected[index].x;
            if (projected[index].x > maximum_x)
                maximum_x = projected[index].x;
            if (minimum_y > projected[index].y)
                minimum_y = projected[index].y;
            if (projected[index].y > maximum_y)
                maximum_y = projected[index].y;
        }
    }

    if (maximum_x >= static_cast<float>(viewport.viewport.x) + native_zero_56e0e8 &&
        0.0f + native_cull_screen_width_56cdac + static_cast<float>(viewport.viewport.x) >= minimum_x &&
        maximum_y >= static_cast<float>(viewport.viewport.y) + native_zero_56e0e8 &&
        0.0f + native_cull_screen_height_56cda8 + static_cast<float>(viewport.viewport.y) >= minimum_y)
        return 0;
    return 1;
}

} // namespace th20
