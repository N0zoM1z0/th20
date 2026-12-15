#pragma once
#include "AnimationHandle.hpp"
#include "Angle.hpp"
#include "SpriteVertices.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {
class SprtInf;
struct Context;

// Native constructor, allocation widths and grid/strip consumers establish all
// nine words. Compiler initialization independently corroborates the class tag.
class RenderMeshInf {
public:
    std::int32_t columns, rows;
    AnimationHandle root;
    AnimationHandle* strip_handles;
    SprtInf** strips;
    sprtVERTEXC* vertices;
    FVector* positions;
    std::int32_t view_index;
    Context* context;
    RenderMeshInf(std::int32_t columns,std::int32_t rows,std::int32_t surface,std::int32_t view);
    ~RenderMeshInf();
    void select_context(std::int32_t index);
    void initialize(float x,float y,float width,float height);
    void initialize_surface_grid(float x,float y,float width,float height);
    void update_strips();
    void set_update_callback(std::int32_t (*callback)(SprtInf*));
};
struct EnemyMeshOwner {
    RenderMeshInf* mesh = nullptr;
    std::uint32_t field_04 = 0;
    float radius = 0.0f, current_radius = 0.0f;
    std::uint32_t color = 0;
    Angle phase_x{}, phase_y{};
    EnemyMeshOwner() = default;
    ~EnemyMeshOwner();
};
// Native cdecl passes all three coordinates by value; z is not consumed.
void render_mesh_uv(FVector position,float& u,float& v);
float squared_norm_xy(const FVector& value);
#if defined(_M_IX86)
static_assert(sizeof(RenderMeshInf)==0x24);
static_assert(offsetof(RenderMeshInf,positions)==0x18);
static_assert(sizeof(EnemyMeshOwner)==0x1c);
static_assert(offsetof(EnemyMeshOwner,phase_x)==0x14);
#endif
} // namespace th20
