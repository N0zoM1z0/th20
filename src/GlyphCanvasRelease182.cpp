// Complete 182-byte game-owned GDI bitmap/DC resource release.
// This is a native boolean return, not the old speculative void method.
// The receiver itself is read directly at every real native field access:
// caching a duplicate bytes pointer would add a false compiler stack slot.
#include "NativeGlyphCanvasStorage.hpp"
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
