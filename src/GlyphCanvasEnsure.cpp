// Creates a text bitmap in the requested format, falling back to a simpler
// format when creation fails. Also holds the small canvas accessors.
#include "AflDIB.hpp"
namespace th20 {
bool AflDIB::ensure_format(
    std::int32_t width,std::int32_t height,std::int32_t pixel_format) {
    if (create_gdi_surface(width,height,pixel_format)) return true;
    if (pixel_format == 0x19 || pixel_format == 0x1A) {
        return create_gdi_surface(width,height,0x15);
    }
    if (pixel_format == 0x17) {
        return create_gdi_surface(width,height,0x16);
    }
    return false;
}
void* AflDIB::canvas_dc() const {
    return device_context;
}
std::uint8_t* AflDIB::bitmap_pixels() const {
    return static_cast<std::uint8_t*>(pixel_bytes);
}
std::int32_t AflDIB::pixel_stride() const {
    return stride;
}

std::int32_t AflDIB::canvas_width() const {
    return width;
}

}
