// Releases the glyph canvas GDI bitmap and DC. Returns a bool.
#include "AflDIB.hpp"
#include <windows.h>
#include <cstdint>
namespace th20 {
bool AflDIB::release_gdi_surface() {
    if (device_context!=nullptr) {
        SelectObject(
            device_context,
            previous_object);
        DeleteDC(device_context);
        DeleteObject(bitmap);
        format=-1;
        width=0;
        height=0;
        device_context=nullptr;
        bitmap=nullptr;
        previous_object=nullptr;
        pixel_bytes=nullptr;
        return true;
    }
    return false;
}
}
