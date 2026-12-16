#pragma once
#include "AnimationHandle.hpp"
#include "AnmInstruction.hpp"
#include "Vector3.hpp"
#include <atomic>
#include <cstddef>
#include <memory_resource>
#include <string>
struct IDirect3DTexture9;
namespace th20 {
class SprtInf;
struct AnmHeader;
struct TextureRecordFlags { std::uint32_t bits; };
// Textures and external images are released by Renderer/File clearing;
// releasing the array storage does not destroy either resource.
struct SprtGroupTexInf {
    IDirect3DTexture9* texture;
    std::uint8_t* external_bytes;
    std::uint32_t external_size, bytes_per_pixel;
    AnmHeader* header;
    TextureRecordFlags flags;
    SprtGroupTexInf() noexcept;
};
struct SprtDataInf {
    std::uint32_t file_id, texture_index, texture_id;
    float left, top, right, bottom;
    float texture_height, texture_width;
    // Construction and loading both treat these values as float lanes.
    float pivot_x, pivot_y, scale_x, scale_y, rotation;
    float u0, v0, u1, v1;
    float height, width, texture_scale_x, texture_scale_y;
    SprtDataInf() noexcept;
};
static_assert(sizeof(TextureRecordFlags)==4);
static_assert(sizeof(SprtDataInf)==0x58);
static_assert(offsetof(SprtDataInf,pivot_x)==0x24);
static_assert(offsetof(SprtDataInf,u0)==0x38);
static_assert(offsetof(SprtDataInf,texture_scale_x)==0x50);
class SprtGroupInf {
public:
    std::uint32_t id;
    std::uint32_t file_index();
    std::pmr::string filename, stem;
    std::uint8_t* bytes;
    SprtInf* templates;
    std::int32_t texture_count;
    std::uint32_t script_count, sprite_count;
    SprtDataInf* sprites;
    AnmInstruction** scripts;
    SprtGroupTexInf* textures;
    std::atomic<std::uint32_t> stage;
    std::uint32_t release_pending, texture_bytes, spawn_count, auxiliary_allocation;
    AnmInstruction* script(std::int32_t index);
    std::uint32_t texture_id(std::uint32_t index);
    SprtGroupTexInf* texture_record(std::int32_t index);
    IDirect3DTexture9* texture(std::int32_t index);
    void store_sprite(std::int32_t index,const SprtDataInf& source);
    SprtDataInf* sprite(std::int32_t index);
    // Apply a file-owned SprtDataInf record to the SprtInf state.
    std::int32_t apply_sprite(SprtInf* animation,std::int32_t sprite_index);
    std::int32_t apply_sprite_forward(SprtInf* animation,std::int32_t script);
    std::int32_t initialize_sprite(SprtInf* animation, std::int32_t sprite_index);
    void apply_template(SprtInf* animation, std::int32_t script);
    SprtGroupInf();
    ~SprtGroupInf();
    // Releasing loaded resources goes through the Renderer.
    void clear();
    // Script load/reset (0x004383A0); bind_animation (0x00438380) is the
    // separate short wrapper.
    void load_script(SprtInf* animation, std::int32_t script);
    std::int32_t prepare_template(SprtInf* animation, std::int32_t script);
    void bind_animation(SprtInf* animation, std::int32_t script);
    // Parent binding prepares the SprtInf before its VM update.
    void bind_animation(SprtInf* animation, std::int32_t script, SprtInf* parent);
    // VM child-spawn helper: creates a child SprtInf under the supplied
    // parent and returns its renderer registration by value.
    SprtID spawn_child(std::int32_t script,SprtInf* parent,std::uint32_t flags);
    // VM variant that applies a template, inherits parent transform state,
    // and executes the new SprtInf before renderer registration.
    SprtID spawn_child_and_update(std::int32_t script,SprtInf* parent,std::uint32_t flags);
    SprtID spawn(const char* expected_stem, std::int32_t script,
                          const FVector& position, float rotation,
                          std::int32_t layer, SprtInf** output);
    SprtID spawn(const char* expected_stem,std::int32_t script,
                          std::int32_t layer,SprtInf** output);
    // Non-spatial spawn with flag bit 1 set.
    // Non-spatial spawn at draw layer -1 with flag 4.
    SprtID spawn_secondary(const char* expected_stem, std::int32_t script,
                                std::int32_t layer, SprtInf** output);
    SprtID spawn_secondary(const char* expected_stem, std::int32_t script,
                                SprtInf** output);
    SprtID spawn_front(const char* expected_stem,std::int32_t script,
                                std::int32_t layer,SprtInf** output);
    // Positioned spawn with flag 2 (0x0049CBB0).
    SprtID spawn_front_at(const char* expected_stem,std::int32_t script,
                                         const FVector& position,float rotation,
                                         std::int32_t layer,SprtInf** output);
    SprtID spawn_entity_positioned(const char* expected_stem,std::int32_t script,
                               const FVector& position,float rotation,
                               std::int32_t layer,SprtInf** output);
    SprtID spawn_secondary(const char* expected_stem, std::int32_t script,
                                const FVector& position, SprtInf** output);
    // Full VM creation; accepts a null position and an optional output.
    SprtID spawn(const char* expected_stem,std::int32_t script,
                          const FVector* position,float rotation,std::int32_t layer,
                          std::uint32_t flags,SprtInf** output);
    std::int32_t load_resource(const char* path);
    SprtID spawn_with_renderer_choice(const char* expected_stem,
    std::int32_t script, const FVector* position, float rotation,
    std::int32_t special);
    IDirect3DTexture9* loaded_texture(std::int32_t index);
};
#if defined(_M_IX86)
static_assert(sizeof(SprtGroupTexInf)==0x18);
static_assert(offsetof(SprtGroupTexInf,header)==0x10);
static_assert(offsetof(SprtGroupTexInf,flags)==0x14);
static_assert(sizeof(SprtGroupInf)==0x70);
static_assert(offsetof(SprtGroupInf,bytes)==0x3c);
static_assert(offsetof(SprtGroupInf,sprites)==0x50);
static_assert(offsetof(SprtGroupInf,stage)==0x5c);
#endif
}
