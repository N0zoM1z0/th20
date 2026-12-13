#pragma once
#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
#include "Worker.hpp"
#include "Matrix4.hpp"
#include "SpriteVertices.hpp"
#include "NativeRendererPoolRegister.hpp"
#include "EffectParameters.hpp"
#include <array>
#include <string_view>
struct IDirect3DVertexBuffer9;

namespace th20 {
struct SpriteData;

// Native four records at +0x18, each independently constructed from ten
// scalar words. Their field semantics are not yet fully classified.
struct RendererRecord {
    std::uint32_t field_00 = 0, field_04 = 0, field_08 = 0, field_0c = 0;
    std::uint32_t field_10 = 0, field_14 = 0, field_18 = 0, field_1c = 0;
    std::uint32_t field_20 = 0, field_24 = 0;
    RendererRecord() noexcept = default;
};
static_assert(sizeof(RendererRecord) == 0x28);

struct RendererGroup {
    IntrusiveList<Animation> main, secondary, staging;
    RendererGroup();
    AnimationHandle spawn_normal_44b7f0(Animation* anim);
    AnimationHandle spawn_flag2_44b840(Animation* anim);
    AnimationHandle spawn_flag4_44b8e0(Animation* anim);
    AnimationHandle spawn_flag6_44b890(Animation* anim);
    int classify_primary_44a090(int identifier);
    int classify_secondary_44a210(int identifier);
};

struct RendererGroupArray {
    RendererGroup records[1];
    RendererGroupArray() noexcept;
    RendererGroup& operator[](std::size_t index);
};
void __fastcall apply_renderer_staging_449fa0(RendererGroup* renderer);

// Owning storage: all three fixed arrays have native element types and
// independently observed counts. Unknown scalar fields retain their offsets.
// The existing AnimationPoolOwner remains the zero-offset borrowed interface.
class AnimationRendererStorage : public AnimationPoolOwner {
public:
    std::uint8_t field_00 = 0;
    Worker worker_4;
    std::uint32_t field_14 = 0;
    RendererRecord records_18[4];
    std::uint32_t field_b8 = 0, field_bc = 0, field_c0 = 0, field_c4 = 0;
    float field_c8 = 0, field_cc = 0, field_d0 = 0, field_d4 = 0;
    std::uint32_t field_d8 = 0;
    Animation resident_dc;
    std::int32_t selected_view = 0, alternate_view = 0;
    RendererGroupArray renderers;
    AnimationPool pool;
    std::uint32_t field_6000710 = 0, field_6000714 = 0;
    IntrusiveLink<Animation> free_head;
    IntrusiveLink<Animation>* free_tail = nullptr;
    std::array<AnimationFile*, 42> files{};
    Matrix4 matrix;
    Animation resident_6000818;
    // A four-byte interval separates the resident Animation and the next
    // independently observed scalar. No constructor write is observed here.
    std::uint32_t field_6000dfc;
    std::uint32_t field_6000e00 = 0, field_6000e04 = 0;
    std::int32_t texture_id = 0;
    std::uint8_t field_6000e0c = 0, field_6000e0d = 0, field_6000e0e = 0;
    std::uint8_t field_6000e0f = 0, field_6000e10 = 0, field_6000e11 = 0;
    std::uint8_t field_6000e12 = 0, field_6000e13 = 0, field_6000e14 = 0;
    SpriteData* cached_sprite = nullptr;
    IDirect3DVertexBuffer9* corner_vertex_buffer = nullptr;
    SpriteCorner corners[4];
    std::uint32_t quad_count = 0;
    SpriteTexturedVertex textured_vertices[0x100000];
    SpriteTexturedVertex* textured_current = nullptr;
    SpriteTexturedVertex* textured_begin = nullptr;
    std::uint32_t field_7c00e7c = 0;
    SpriteColoredVertex colored_vertices[0x10000];
    SpriteColoredVertex* colored_current = nullptr;
    SpriteColoredVertex* colored_begin = nullptr;
    NativeGenerationPool generation;
    PackedColor draw_color;
    std::uint32_t color_override = 0;

    AnimationRendererStorage() noexcept;
    void load_resources_44d020();
    std::int32_t postload_group(AnimationFile*, std::uint32_t, std::int32_t, std::int32_t, struct NativeAnmGroupHeader*);
    AnimationFile* postload_file(AnimationFile*);
    bool files_ready();
    AnimationFile* find_file(std::string_view filename);
    std::int32_t update_44dfb0();
    void release_vertex_buffer_4dab40();
    void set_draw_tint(std::uint32_t color);
    int prefer_alternate_44c8a0();
    RendererGroup* choose_renderer_44c8c0(int view);
    AnimationHandle register_44c8f0(Animation* anim);
    int select_renderer_group_449e40(int identifier);
    void clear_view_selection_44ee70();
    void reset_layer_marker_4dd820();
    ~AnimationRendererStorage() noexcept;
};

#if defined(_M_IX86)
static_assert(offsetof(AnimationRendererStorage, worker_4) == 4);
static_assert(offsetof(AnimationRendererStorage, records_18) == 0x18);
static_assert(offsetof(AnimationRendererStorage, resident_dc) == 0xdc);
static_assert(offsetof(AnimationRendererStorage, renderers) == 0x6c8);
static_assert(offsetof(AnimationRendererStorage, pool) == 0x710);
static_assert(offsetof(AnimationRendererStorage, free_head) == 0x6000718);
static_assert(offsetof(AnimationRendererStorage, files) == 0x6000730);
static_assert(offsetof(AnimationRendererStorage, matrix) == 0x60007d8);
static_assert(offsetof(AnimationRendererStorage, resident_6000818) == 0x6000818);
static_assert(offsetof(AnimationRendererStorage, corner_vertex_buffer) == 0x6000e1c);
static_assert(offsetof(AnimationRendererStorage, corners) == 0x6000e20);
static_assert(offsetof(AnimationRendererStorage, textured_vertices) == 0x6000e74);
static_assert(offsetof(AnimationRendererStorage, colored_vertices) == 0x7c00e80);
static_assert(offsetof(AnimationRendererStorage, generation) == 0x7d40e88);
static_assert(offsetof(AnimationRendererStorage, draw_color) == 0x7d40e8c);
static_assert(offsetof(AnimationRendererStorage, color_override) == 0x7d40e90);
static_assert(sizeof(AnimationRendererStorage) == 0x7d40e94);
#endif

} // namespace th20
