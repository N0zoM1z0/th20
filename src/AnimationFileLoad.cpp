// SprtGroupInf resource loader. The path is a 260-byte narrow buffer
// formatted with "%s" (0x0056E0E4) through sprintf_s<260>.
#include "AnmGroupHeader.hpp"
#include "GameResourceIo.hpp"
#include "Animation.hpp"
#include "DiagnosticObjectFactories.hpp"
#include <filesystem>
#include <cstdio>
#include <string>
#include <cstdint>
namespace th20 {
std::int32_t SprtGroupInf::load_resource(const char* requested) {
    char file_path[260];
    sprintf_s(file_path,"%s",requested);
    std::uint8_t* raw=read_game_resource(file_path,nullptr,0);
    if (raw==nullptr) return -1;

    // All four counters are initialized right after the resource loads,
    // before the path conversion scopes.
    std::uint32_t group_count=0;
    std::uint32_t scripts_total=0;
    std::uint32_t sprites_total=0;
    std::int32_t index=0;
    // The buffer is stored at SprtGroupInf+0x3C.
    bytes=raw;
    std::filesystem::path disk_path(requested);
    filename=disk_path.filename().string<char>(std::allocator<char>{});
    stem=disk_path.stem().string<char>(std::allocator<char>{});

    const AnmGroupHeader* group=
        reinterpret_cast<const AnmGroupHeader*>(raw);
    for (;;) {
        ++group_count;
        scripts_total+=group->script_count;
        sprites_total+=group->sprite_count;
        if (group->next_header_offset==0) break;
        group=reinterpret_cast<const AnmGroupHeader*>(
            reinterpret_cast<const std::uint8_t*>(group)+group->next_header_offset);
    }
    texture_count=static_cast<std::int32_t>(group_count);
    textures=process_allocator->allocate_array<SprtGroupTexInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.cpp:905 SprtGroupTexInf",
        static_cast<std::int32_t>(group_count));
    sprites=process_allocator->allocate_array<SprtDataInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.cpp:906 SprtDataInf",
        static_cast<std::int32_t>(sprites_total));
    scripts=process_allocator->allocate_array<AnmInstruction*>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.cpp:907 int*",
        static_cast<std::int32_t>(scripts_total));
    script_count=scripts_total;
    sprite_count=sprites_total;

    group=reinterpret_cast<const AnmGroupHeader*>(raw);
    for (;;) {
        // Success is returned even when one group decoder fails; that path
        // has its own early return and destructor before the final-group tail.
        const std::int32_t result=
            current_animation_pool
                ->parse_group(this,index,group);
        if (result<0) return 0;
        ++index;
        if (group->next_header_offset==0) break;
        group=reinterpret_cast<const AnmGroupHeader*>(
            reinterpret_cast<const std::uint8_t*>(group)+group->next_header_offset);
    }
    // After the loop, the final group falls through to template allocation.
    // A failed group returns earlier with its own path destructor; the two
    // exits must stay separate.
    templates=process_allocator->allocate_array<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.cpp:929 SprtInf",
        static_cast<std::int32_t>(scripts_total));
    return 0;
}
}
