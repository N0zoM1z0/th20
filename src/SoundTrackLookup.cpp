#include "SoundInf.hpp"
#include "SecureCrt.hpp"

namespace th20 {

std::int32_t SoundInf::find_track(const char* path) {
    int index = 0;
    const char* filename = std::strchr(path, '/');
    if (!filename)
        filename = std::strchr(path, '\\');
    char name[128];
    if (!filename)
        strcpy_s(name, sizeof(name), path);
    else
        strcpy_s(name, sizeof(name), &filename[1]);
    while (track_formats[index].name[0]) {
        if (!std::strcmp(track_formats[index].name, name))
            break;
        ++index;
    }
    if (!track_formats[index].name[0])
        index = 0;
    return index;
}

} // namespace th20
