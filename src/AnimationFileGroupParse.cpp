// Renderer-side SprtGroupInf ANM group parser, called by the group loader
// with the SprtGroupInf passed separately. The entry result store is
// distinct from the resource length, which the reader writes on success.
#include "AnmGroupHeader.hpp"
#include "GameResourceIo.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticLog.hpp"
// The three diagnostic messages below are CP932 strings; DiagnosticLog is
// the shared game logger.
#include <cstdio>
#include <cstdint>
namespace th20 {
extern const char anm_unreadable_error[] = "\x83""A\x83""j\x83""\x81""\x82""\xaa""\x93""\xc7""\x82""\xdd""\x8d""\x9e""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x8e""\xb8""\x82""\xed""\x82""\xea""\x82""\xc4""\x82""\xe9""\x82""\xa9""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
extern const char anm_version_error[] = "\x83""A\x83""j\x83""\x81""\x82""\xcc""\x83""o\x81""[\x83""W\x83""\x87""\x83""\x93""\x82""\xaa""\x88""\xe1""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
extern const char anm_texture_unreadable_error[] = "\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x93""\xc7""\x82""\xdd""\x8d""\x9e""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x8e""\xb8""\x82""\xed""\x82""\xea""\x82""\xc4""\x82""\xe9""\x82""\xa9""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
std::int32_t SprtCtrlInf::parse_group(
    SprtGroupInf* file, std::int32_t index,
    const AnmGroupHeader* group) {
    // Initialization happens before any header validation.
    [[maybe_unused]] std::int32_t result = 0;
    std::int32_t length;
    if (group==nullptr) {
        report_log_error(&diagnostic_log,anm_unreadable_error);
        return -1;
    }
    const AnmGroupHeader* record=group;
    if (record->signature!=8) {
        report_log_error(&diagnostic_log,anm_version_error);
        return -1;
    }
    if (record->has_embedded_texture==0) {
        const char* texture_path=reinterpret_cast<const char*>(record)
            +record->embedded_name_offset;
        if (texture_path[0]!='@') {
            char name[260];
            sprintf_s(name,"%s",texture_path);
            auto* bytes=read_game_resource(name,&length,1);
            if (!bytes) {
                report_log_error(&diagnostic_log,anm_texture_unreadable_error,texture_path);
                return -1;
            }
            file->textures[index].external_size=static_cast<std::uint32_t>(length);
            file->textures[index].external_bytes=bytes;
        }
    }
    return 1;
}
}
