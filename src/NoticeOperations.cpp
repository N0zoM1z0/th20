#include "Cursor.hpp"
#include "AnimationFile.hpp"
#include <cstdarg>
#include <cstdio>

namespace th20 {

std::int32_t Cursor::minus(std::int32_t value) {
    return current - value;
}

std::int32_t Cursor::at_most(std::int32_t value) {
    return current <= value ? 1 : 0;
}

std::int32_t Cursor::at_least(std::int32_t value) {
    return current >= value ? 1 : 0;
}

TextureRecord* AnimationFile::texture_record(std::int32_t index) {
    return &textures[index];
}

IDirect3DTexture9* AnimationFile::texture(std::int32_t index) {
    return textures[index].texture;
}

void format_notice_image(char* output, const char* format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    vsprintf_s(output, 128, format, arguments);
}

} // namespace th20
