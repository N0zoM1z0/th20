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
class Animation;
struct AnmHeader;
struct TextureRecordFlags { std::uint32_t bits; };
// GPU and external-image retirement belongs to Renderer/File clearing.
// Array storage release does not destroy either pointed-to resource.
struct TextureRecord {
    IDirect3DTexture9* texture;
    std::uint8_t* external_bytes;
    std::uint32_t external_size, bytes_per_pixel;
    AnmHeader* header;
    TextureRecordFlags flags;
    TextureRecord() noexcept;
};
struct SpriteData {
    std::uint32_t file_id, texture_index, texture_id;
    float left, top, right, bottom;
    float extent_1c, extent_20;
    // Independent construction and loading use float lanes for these values.
    float field_24, field_28, field_2c, field_30, field_34;
    float u0, v0, u1, v1;
    float extent_48, extent_4c, scale_50, scale_54;
    SpriteData() noexcept;
};
static_assert(sizeof(TextureRecordFlags)==4);
static_assert(sizeof(SpriteData)==0x58);
static_assert(offsetof(SpriteData,field_24)==0x24);
static_assert(offsetof(SpriteData,u0)==0x38);
static_assert(offsetof(SpriteData,scale_50)==0x50);
class AnimationFile {
public:
    std::uint32_t id;
    std::uint32_t file_index();
    std::pmr::string filename, stem;
    std::uint8_t* bytes;
    Animation* templates;
    std::int32_t texture_count;
    std::uint32_t script_count, sprite_count;
    SpriteData* sprites;
    AnmInstruction** scripts;
    TextureRecord* textures;
    std::atomic<std::uint32_t> stage;
    std::uint32_t field_60, field_64, field_68, field_6c;
    AnmInstruction* script(std::int32_t index);
    std::uint32_t texture_id(std::uint32_t index);
    TextureRecord* texture_record(std::int32_t index);
    IDirect3DTexture9* texture(std::int32_t index);
    void store_sprite(std::int32_t index,const SpriteData& source);
    SpriteData* sprite(std::int32_t index);
    // Apply a file-owned SpriteData record to the native Animation state.
    std::int32_t apply_sprite(Animation* animation,std::int32_t sprite_index);
    std::int32_t apply_sprite_forward(Animation* animation,std::int32_t script);
    std::int32_t initialize_sprite(Animation* animation, std::int32_t sprite_index);
    void apply_template(Animation* animation, std::int32_t script);
    AnimationFile();
    ~AnimationFile();
    // Loaded-resource retirement still requires the actual Renderer protocol.
    void clear();
    // Separate 338B native script load/reset at 0x004383A0, not the
    // 32B bind_animation wrapper at 0x00438380.
    void load_script(Animation* animation, std::int32_t script);
    std::int32_t prepare_template(Animation* animation, std::int32_t script);
    void bind_animation(Animation* animation, std::int32_t script);
    // Parent binding prepares the actual Animation before its VM update.
    void bind_animation(Animation* animation, std::int32_t script, Animation* parent);
    // VM child-spawn helper: creates a child Animation under the supplied
    // parent and returns its renderer registration by value.
    AnimationHandle spawn_child(std::int32_t script,Animation* parent,std::uint32_t flags);
    // VM variant that applies a template, inherits parent transform state,
    // and executes the new Animation before renderer registration.
    AnimationHandle spawn_child_and_update(std::int32_t script,Animation* parent,std::uint32_t flags);
    AnimationHandle spawn(const char* expected_stem, std::int32_t script,
                          const Vector3& position, float rotation,
                          std::int32_t layer, Animation** output);
    AnimationHandle spawn(const char* expected_stem,std::int32_t script,
                          std::int32_t layer,Animation** output);
    // Real 57-byte native wrapper: non-spatial spawn with flag bit 1 set.
    // Native 55-byte wrapper: non-spatial spawn at draw layer -1 with flag 4.
    AnimationHandle spawn_flag4(const char* expected_stem, std::int32_t script,
                                std::int32_t layer, Animation** output);
    AnimationHandle spawn_flag4(const char* expected_stem, std::int32_t script,
                                Animation** output);
    AnimationHandle spawn_flag2(const char* expected_stem,std::int32_t script,
                                std::int32_t layer,Animation** output);
    // Native 61-byte positioned flag-2 wrapper at 0x0049CBB0.
    AnimationHandle spawn_flag2_position(const char* expected_stem,std::int32_t script,
                                         const Vector3& position,float rotation,
                                         std::int32_t layer,Animation** output);
    AnimationHandle spawn_flag8(const char* expected_stem,std::int32_t script,
                               const Vector3& position,float rotation,
                               std::int32_t layer,Animation** output);
    AnimationHandle spawn_flag4(const char* expected_stem, std::int32_t script,
                                const Vector3& position, Animation** output);
    // Full native VM creation supports a null position and optional output.
    AnimationHandle spawn(const char* expected_stem,std::int32_t script,
                          const Vector3* position,float rotation,std::int32_t layer,
                          std::uint32_t flags,Animation** output);
};
#if defined(_M_IX86)
static_assert(sizeof(TextureRecord)==0x18);
static_assert(offsetof(TextureRecord,header)==0x10);
static_assert(offsetof(TextureRecord,flags)==0x14);
static_assert(sizeof(AnimationFile)==0x70);
static_assert(offsetof(AnimationFile,bytes)==0x3c);
static_assert(offsetof(AnimationFile,sprites)==0x50);
static_assert(offsetof(AnimationFile,stage)==0x5c);
#endif
}
