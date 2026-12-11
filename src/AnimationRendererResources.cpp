#include "AnimationRendererStorage.hpp"
#include "Graphics.hpp"

#include <cstring>

namespace th20 {

// World-space diffuse vertices preserve their color lane while the corner
// resource initializes the position and UV fields.
SpriteWorldTexturedVertex native_resource_quad_vertices[4] = {
    {Vector3::zero(), 0xffffffffu, 0.0f, 0.0f},
    {Vector3::zero(), 0xffffffffu, 0.0f, 0.0f},
    {Vector3::zero(), 0xffffffffu, 0.0f, 0.0f},
    {Vector3::zero(), 0xffffffffu, 0.0f, 0.0f},
};

void AnimationRendererStorage::load_resources_44d020() {
    corners[2].position.x = -128.0f;
    corners[0].position.x = -128.0f;
    corners[3].position.x = 128.0f;
    corners[1].position.x = 128.0f;
    corners[1].position.y = -128.0f;
    corners[0].position.y = -128.0f;
    corners[3].position.y = 128.0f;
    corners[2].position.y = 128.0f;
    corners[3].position.z = 0.0f;
    corners[2].position.z = 0.0f;
    corners[1].position.z = 0.0f;
    corners[0].position.z = 0.0f;
    corners[2].u = 0.0f;
    corners[0].u = 0.0f;
    corners[3].u = 1.0f;
    corners[1].u = 1.0f;
    corners[1].v = 0.0f;
    corners[0].v = 0.0f;
    corners[3].v = 1.0f;
    corners[2].v = 1.0f;

    native_resource_quad_vertices[0].position = corners[0].position;
    native_resource_quad_vertices[1].position = corners[1].position;
    native_resource_quad_vertices[2].position = corners[2].position;
    native_resource_quad_vertices[3].position = corners[3].position;
    native_resource_quad_vertices[0].u = corners[0].u;
    native_resource_quad_vertices[0].v = corners[0].v;
    native_resource_quad_vertices[1].u = corners[1].u;
    native_resource_quad_vertices[1].v = corners[1].v;
    native_resource_quad_vertices[2].u = corners[2].u;
    native_resource_quad_vertices[2].v = corners[2].v;
    native_resource_quad_vertices[3].u = corners[3].u;
    native_resource_quad_vertices[3].v = corners[3].v;

    SpriteCorner* locked = nullptr;
    process_graphics.get_device()->CreateVertexBuffer(
        sizeof(corners) * 9, 0, D3DFVF_XYZ | D3DFVF_TEX1,
        D3DPOOL_MANAGED, &corner_vertex_buffer, nullptr);
    void* raw_data;
    corner_vertex_buffer->Lock(0, 0, &raw_data, 0);
    locked = static_cast<SpriteCorner*>(raw_data);
    if (!locked)
        return;
    {
        std::memcpy(&locked[0], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y += 128.0f;
        std::memcpy(&locked[12], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y -= 256.0f;
        std::memcpy(&locked[24], corners, sizeof(corners));

        for (int i = 0; i < 4; ++i)
            corners[i].position.x += 128.0f;
        for (int i = 0; i < 4; ++i)
            corners[i].position.y += 128.0f;
        std::memcpy(&locked[4], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y += 128.0f;
        std::memcpy(&locked[16], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y -= 256.0f;
        std::memcpy(&locked[28], corners, sizeof(corners));

        for (int i = 0; i < 4; ++i)
            corners[i].position.x -= 256.0f;
        for (int i = 0; i < 4; ++i)
            corners[i].position.y += 128.0f;
        std::memcpy(&locked[8], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y += 128.0f;
        std::memcpy(&locked[20], corners, sizeof(corners));
        for (int i = 0; i < 4; ++i)
            corners[i].position.y -= 256.0f;
        std::memcpy(&locked[32], corners, sizeof(corners));

        corner_vertex_buffer->Unlock();
        process_graphics.get_device()->SetStreamSource(0, corner_vertex_buffer, 0, sizeof(SpriteCorner));
    }
}

} // namespace th20
