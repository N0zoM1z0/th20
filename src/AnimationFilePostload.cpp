#include "SprtCtrlInf.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include "NativeRendererTextureCreate.hpp"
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
    std::uint32_t unread_reserved_first, unread_reserved_second, unread_reserved_third, unread_reserved_fourth, unread_reserved_fifth;
};
static_assert(sizeof(PostloadGroupHeader) == 0x40);

struct AnmSpriteRecord {
    std::int32_t id;
    float x, y, width, height;
    float pivot_x, pivot_y, scale_x, scale_y, rotation;
};

std::int32_t SprtCtrlInf::postload_group(SprtGroupInf* file,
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
    if (!header->has_embedded_texture) {
        const char* texture_name = reinterpret_cast<const char*>(header) + header->embedded_name_offset;
        if (texture_name[0] == '@') {
            if (texture_name[1] == 'R') {
                header->texture_width = static_cast<std::uint16_t>(window_state.scaled_width);
                header->texture_height = static_cast<std::uint16_t>(window_state.scaled_height);
                reinterpret_cast<NativeRendererTextureOwner*>(this)->create_render_target(
                    &file->textures[group_index], window_state.scaled_width, window_state.scaled_height);
            } else {
                file->texture_bytes += reinterpret_cast<NativeRendererTextureOwner*>(this)->create_dynamic_texture(
                    &file->textures[group_index], header->texture_width, header->texture_height, header->texture_format);
            }
        } else {
            int bytes = this->create_uploaded_texture(
                &file->textures[group_index], header->texture_format, 0,
                header->texture_width, header->texture_height,
                header->texture_x, header->texture_y,
                header->clipped_width, header->clipped_height);
            if (bytes < 0) {
                ecl_diagnostic_hint("\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x8d""\xec""\x90""\xac""\x82""\xc5""\x82""\xab""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\n", file->filename.c_str());
                return -1;
            } else {
                file->texture_bytes += bytes;
            }
        }
    } else {
        int bytes = this->create_embedded_texture(
            &file->textures[group_index],
            reinterpret_cast<const EmbeddedTextureHeader*>(reinterpret_cast<std::uint8_t*>(header) + header->embedded_texture_offset),
            header->texture_format, header->texture_width, header->texture_height);
        if (bytes < 0) {
            ecl_diagnostic_hint("\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x8d""\xec""\x90""\xac""\x82""\xc5""\x82""\xab""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\n", file->filename.c_str());
            return -1;
        } else {
            file->texture_bytes += bytes;
        }
    }
    D3DSURFACE_DESC desc;
    { file->textures[group_index].texture->GetLevelDesc(0, &desc); }
    SprtDataInf sprite;
    auto* offsets = reinterpret_cast<std::uint32_t*>(&header[1]);
    int i;
    for (i = 0; i < header->sprite_count; ++i, ++offsets) {
        auto* record = reinterpret_cast<AnmSpriteRecord*>(reinterpret_cast<std::uint8_t*>(header) + *offsets);
        sprite.file_id = file->id;
        sprite.texture_id = file->texture_id(group_index);
        sprite.texture_index = group_index;
        sprite.texture_scale_x = static_cast<float>(desc.Width) / header->texture_width;
        sprite.texture_scale_y = static_cast<float>(desc.Height) / header->texture_height;
        sprite.left = record->x * sprite.texture_scale_x;
        sprite.top = record->y * sprite.texture_scale_y;
        sprite.right = (record->x + record->width) * sprite.texture_scale_x;
        sprite.bottom = (record->y + record->height) * sprite.texture_scale_y;
        sprite.texture_width = static_cast<float>(desc.Width);
        sprite.texture_height = static_cast<float>(desc.Height);
        sprite.pivot_x = record->pivot_x;
        sprite.pivot_y = record->pivot_y;
        sprite.scale_x = record->scale_x;
        sprite.scale_y = record->scale_y;
        sprite.rotation = record->rotation;
        file->store_sprite(sprite_index, sprite);
        ++sprite_index;
    }
    for (i = 0; i < header->script_count; ++i, offsets += 2) {
        file->scripts[script_index] = reinterpret_cast<AnmInstruction*>(reinterpret_cast<std::uint8_t*>(header) + offsets[1]);
        ++script_index;
    }
    return 1;
}

SprtGroupInf* SprtCtrlInf::postload_file(SprtGroupInf* file) {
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
        file->templates[index].script_time = -1;
        file->templates[index].age = -1;
        file->templates[index].update();
    }
    file->stage = 0;
    return file;
}

bool SprtCtrlInf::files_ready() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(17));
    if (process_graphics.flags.shutdown_request)
        return true;
    for (auto& file : files) {
        if (file) {
            if (file->release_pending)
                return false;
            else if (file->stage)
                return false;
        }
    }
    return true;
}

std::int32_t SprtGroupInf::prepare_template(SprtInf* animation, std::int32_t script_index) {
    if (!scripts[script_index]) {
        std::memset(animation, 0, sizeof(SprtInf));
        return -1;
    }
    animation->reset();
    animation->clear_pending_fields();
    animation->base.script_id = static_cast<std::uint16_t>(script_index);
    animation->base.script_file_id = id;
    animation->base.sprite_file_id = id;
    animation->base.flags.render_bits.flip_bits = false;
    animation->base.flags.render_bits.mode = 2;
    animation->base.script_index = script_index;
    animation->base.instruction_offset = 0;
    animation->age = 0;
    animation->script_time = 0;
    animation->base.flags.visibility_bits.visible = 0;
    return 0;
}

} // namespace th20
