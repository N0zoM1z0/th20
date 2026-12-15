#include "AnimationRendererStorage.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include "NativeRendererTextureCreate.hpp"
#include "NativeRendererTextureMemoryView.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "LockRegistry.hpp"
#include <d3d9.h>
#include <cstring>

namespace th20 {

// Version-eight records have a 64-byte fixed header followed by sprite
// offsets and pairs of script identifiers/offsets. Preserve unclassified
// header words until their independent consumers are recovered.
struct PostloadGroupHeader : NativeAnmGroupHeader {
    std::uint16_t clipped_width, clipped_height;
    std::uint32_t field_2c, field_30, field_34, field_38, field_3c;
};
static_assert(sizeof(PostloadGroupHeader) == 0x40);

struct AnmSpriteRecord {
    std::int32_t id;
    float x, y, width, height;
    float field_14, field_18, field_1c, scale_x, scale_y;
};

std::int32_t AnimationRendererStorage::postload_group(AnimationFile* file,
    std::uint32_t group_index, std::int32_t sprite_index, std::int32_t script_index,
    NativeAnmGroupHeader* group) {
    [[maybe_unused]] int result = 0;
    if (!group) {
        ecl_diagnostic_hint("\x83""A\x83""j\x83""\x81""\x82""\xaa""\x93""\xc7""\x82""\xdd""\x8d""\x9e""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x8e""\xb8""\x82""\xed""\x82""\xea""\x82""\xc4""\x82""\xe9""\x82""\xa9""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7"" %s\n", file->filename.c_str());
        return -1;
    }
    auto* header = static_cast<PostloadGroupHeader*>(group);
    if (header->signature != 8) {
        report_log_error(&diagnostic_log, "\x83""A\x83""j\x83""\x81""\x82""\xcc""\x83""o\x81""[\x83""W\x83""\x87""\x83""\x93""\x82""\xaa""\x88""\xe1""\x82""\xa2""\x82""\xdc""\x82""\xb7"" %s\n", file->filename.c_str());
        return -1;
    }
    file->textures[group_index].header = reinterpret_cast<AnmHeader*>(header);
    if (!header->flag_20) {
        const char* texture_name = reinterpret_cast<const char*>(header) + header->embedded_name_offset;
        if (texture_name[0] == '@') {
            if (texture_name[1] == 'R') {
                header->texture_width = static_cast<std::uint16_t>(window_state.scaled_width);
                header->texture_height = static_cast<std::uint16_t>(window_state.scaled_height);
                reinterpret_cast<NativeRendererTextureOwner*>(this)->create_render_target_44c150(
                    &file->textures[group_index], window_state.scaled_width, window_state.scaled_height);
            } else {
                file->field_64 += reinterpret_cast<NativeRendererTextureOwner*>(this)->create_dynamic_texture_44c0b0(
                    &file->textures[group_index], header->texture_width, header->texture_height, header->texture_format);
            }
        } else {
            int bytes = reinterpret_cast<NativeRendererTextureMemoryView*>(this)->create_uploaded_texture_44e8f0(
                &file->textures[group_index], header->texture_format, 0,
                header->texture_width, header->texture_height,
                header->texture_x, header->texture_y,
                header->clipped_width, header->clipped_height);
            if (bytes < 0) {
                ecl_diagnostic_hint("\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x8d""\xec""\x90""\xac""\x82""\xc5""\x82""\xab""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\n", file->filename.c_str());
                return -1;
            } else {
                file->field_64 += bytes;
            }
        }
    } else {
        int bytes = reinterpret_cast<NativeRendererTextureMemoryView*>(this)->create_embedded_texture(
            &file->textures[group_index],
            reinterpret_cast<const EmbeddedTextureHeader*>(reinterpret_cast<std::uint8_t*>(header) + header->field_1c),
            header->texture_format, header->texture_width, header->texture_height);
        if (bytes < 0) {
            ecl_diagnostic_hint("\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x8d""\xec""\x90""\xac""\x82""\xc5""\x82""\xab""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\n", file->filename.c_str());
            return -1;
        } else {
            file->field_64 += bytes;
        }
    }
    D3DSURFACE_DESC desc;
    { file->textures[group_index].texture->GetLevelDesc(0, &desc); }
    SpriteData sprite;
    auto* offsets = reinterpret_cast<std::uint32_t*>(&header[1]);
    int i;
    for (i = 0; i < header->sprite_count; ++i, ++offsets) {
        auto* record = reinterpret_cast<AnmSpriteRecord*>(reinterpret_cast<std::uint8_t*>(header) + *offsets);
        sprite.file_id = file->id;
        sprite.texture_id = file->texture_id(group_index);
        sprite.texture_index = group_index;
        sprite.scale_50 = static_cast<float>(desc.Width) / header->texture_width;
        sprite.scale_54 = static_cast<float>(desc.Height) / header->texture_height;
        sprite.left = record->x * sprite.scale_50;
        sprite.top = record->y * sprite.scale_54;
        sprite.right = (record->x + record->width) * sprite.scale_50;
        sprite.bottom = (record->y + record->height) * sprite.scale_54;
        sprite.extent_20 = static_cast<float>(desc.Width);
        sprite.extent_1c = static_cast<float>(desc.Height);
        sprite.field_24 = record->field_14;
        sprite.field_28 = record->field_18;
        sprite.field_2c = record->field_1c;
        sprite.field_30 = record->scale_x;
        sprite.field_34 = record->scale_y;
        file->store_sprite(sprite_index, sprite);
        ++sprite_index;
    }
    for (i = 0; i < header->script_count; ++i, offsets += 2) {
        file->scripts[script_index] = reinterpret_cast<AnmInstruction*>(reinterpret_cast<std::uint8_t*>(header) + offsets[1]);
        ++script_index;
    }
    return 1;
}

AnimationFile* AnimationRendererStorage::postload_file(AnimationFile* file) {
    ecl_diagnostic_hint("::postloadAnim : %d\n", file->id);
    auto* first = reinterpret_cast<NativeAnmGroupHeader*>(file->bytes);
    int stage_index = 0;
    int script_index = 0;
    int sprite_index = 0;
    std::uint32_t group_index = 0;
    int processed = 0;
    auto* header = first;
    for (;;) {
        if (stage_index == file->stage - 1) {
            int status = postload_group(file, group_index, sprite_index, script_index, header);
            if (status < 0) {
                ecl_diagnostic_hint("Error ::postload: %s\n", file->filename.c_str());
                file->stage = 0;
                return nullptr;
            }
            ++processed;
        }
        sprite_index += header->sprite_count;
        script_index += header->script_count;
        ++group_index;
        if (!header->next_header_offset)
            break;
        header = reinterpret_cast<NativeAnmGroupHeader*>(reinterpret_cast<std::uint8_t*>(header) + header->next_header_offset);
        ++stage_index;
        if (stage_index == file->stage || processed) {
            file->stage++;
            return file;
        }
    }
    for (int index = 0; index < static_cast<int>(file->script_count); ++index) {
        file->templates[index].reset();
        file->templates[index].clear_pending_fields();
        file->prepare_template(&file->templates[index], index);
        file->templates[index].timer_4c8 = -1;
        file->templates[index].timer_4d8 = -1;
        file->templates[index].update();
    }
    file->stage = 0;
    return file;
}

bool AnimationRendererStorage::files_ready() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(17));
    if (process_graphics.flags.shutdown_request)
        return true;
    for (auto& file : files) {
        if (file) {
            if (file->field_60)
                return false;
            else if (file->stage)
                return false;
        }
    }
    return true;
}

std::int32_t AnimationFile::prepare_template(Animation* animation, std::int32_t script_index) {
    if (!scripts[script_index]) {
        std::memset(animation, 0, sizeof(Animation));
        return -1;
    }
    animation->reset();
    animation->clear_pending_fields();
    animation->base.field_440 = static_cast<std::uint16_t>(script_index);
    animation->base.field_18 = id;
    animation->base.field_1c = id;
    animation->base.flags.bits_08.other_6_7 = false;
    animation->base.flags.bits_08.mode = 2;
    animation->base.field_24 = script_index;
    animation->base.field_28 = 0;
    animation->timer_4d8 = 0;
    animation->timer_4c8 = 0;
    animation->base.flags.bits_02.bit_10 = 0;
    return 0;
}

} // namespace th20
