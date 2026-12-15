// GDI glyph canvas constructor (0x00414200): clears the 0x124-byte object,
// then sets the GDI defaults.
#include "TextProtocol.hpp"
#include "AflDIB.hpp"
#include <cstring>
namespace th20 {
AflDIB::AflDIB() noexcept {
    std::memset(this,0,sizeof(*this));
    format=glyph_format::none;
    width=0;
    height=0;
    device_context=nullptr;
    bitmap=nullptr;
    previous_object=nullptr;
    pixel_bytes=nullptr;
}
}
