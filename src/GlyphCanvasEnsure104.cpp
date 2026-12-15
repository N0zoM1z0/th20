// Whole original 104B format initialization/fallback for TH20 text bitmaps.
// The three calls always use the genuine 0x00415120 native GDI initializer;
// this view does not claim that still-unreconstructed callee is exact.
#include "NativeGlyphCanvasStorage.hpp"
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
