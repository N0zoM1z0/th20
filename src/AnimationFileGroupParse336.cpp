// Original 336B Renderer-owned AnimationFile ANM group parser.
// The native entry result store is distinct from the resource length,
// which is written by the successful reader.
// The outer 1022B game AnimationFile loader calls this method on the
// actual Renderer process global, passing its AnimationFile separately.
#include "NativeAnimationFileLoadView.hpp"
#include "GameResourceIo.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticLog.hpp"
// The three diagnostic messages below are the original immutable CP932
// string objects; DiagnosticLog is the shared real game logger owner.
#include <cstdio>
#include <cstdint>
namespace th20 {
extern const char native_anm_err_corrupt_56e428[] = "\x83""A\x83""j\x83""\x81""\x82""\xaa""\x93""\xc7""\x82""\xdd""\x8d""\x9e""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x8e""\xb8""\x82""\xed""\x82""\xea""\x82""\xc4""\x82""\xe9""\x82""\xa9""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
extern const char native_anm_err_version_56e464[] = "\x83""A\x83""j\x83""\x81""\x82""\xcc""\x83""o\x81""[\x83""W\x83""\x87""\x83""\x93""\x82""\xaa""\x88""\xe1""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
extern const char native_anm_err_texture_56e488[] = "\x83""e\x83""N\x83""X\x83""`\x83""\x83"" %s \x82""\xaa""\x93""\xc7""\x82""\xdd""\x8d""\x9e""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x81""B\x83""f\x81""[\x83""^\x82""\xaa""\x8e""\xb8""\x82""\xed""\x82""\xea""\x82""\xc4""\x82""\xe9""\x82""\xa9""\x89""\xf3""\x82""\xea""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\r\n";
std::int32_t NativeRendererAnmGroupView::parse_group_44ebf0(
    NativeAnimationFileLoadView* file, std::int32_t index,
    const NativeAnmGroupHeader* group) {
    // Native initialization precedes all header validation.
    [[maybe_unused]] std::int32_t result = 0;
    std::int32_t length;
    if (group==nullptr) {
        report_log_error(&diagnostic_log,native_anm_err_corrupt_56e428);
        return -1;
    }
    const NativeAnmGroupHeader* record=group;
    if (record->signature!=8) {
        report_log_error(&diagnostic_log,native_anm_err_version_56e464);
        return -1;
    }
    if (record->flag_20==0) {
        const char* texture_path=reinterpret_cast<const char*>(record)
            +record->embedded_name_offset;
        if (texture_path[0]!='@') {
            char name[260];
            sprintf_s(name,"%s",texture_path);
            auto* bytes=read_game_resource(name,&length,1);
            if (!bytes) {
                report_log_error(&diagnostic_log,native_anm_err_texture_56e488,texture_path);
                return -1;
            }
            file->textures[index].external_size=static_cast<std::uint32_t>(length);
            file->textures[index].external_bytes=bytes;
        }
    }
    return 1;
}
}
