// Creates the GDI DIB section and DC behind a glyph canvas, then fills the
// pixels with the format's initial alpha value. Each fill arm takes the pixel
// pointer before building its 32-bit or 16-bit fill value.
#include "TextProtocol.hpp"
#include "AflDIB.hpp"
#include "GlyphPixelFormat.hpp"
#include <windows.h>
#include <cstdint>
#include <cstring>
#if defined(_M_IX86)
static_assert(sizeof(BITMAPV4HEADER)==0x6C);
#endif
namespace th20 {

bool AflDIB::create_gdi_surface(
    std::int32_t width,std::int32_t height,std::int32_t format) {
 release_gdi_surface();
 BITMAPV4HEADER info;
 std::memset(&info,0,sizeof(info));
 const auto* descriptor=find_pixel_format(format);
 if (descriptor==nullptr) return false;
 const std::int32_t stride = (((width * static_cast<std::int32_t>(descriptor->bits_per_pixel)) / 8)+3)/4*4;
 info.bV4Size=sizeof(info);
 info.bV4Width=width;
 info.bV4Height=-(height+1);
 info.bV4Planes=1;
 info.bV4BitCount=static_cast<WORD>(descriptor->bits_per_pixel);
 info.bV4SizeImage=height*stride;
 if (format!=glyph_format::x1r5g5b5 && format!=glyph_format::x8r8g8b8) {
  info.bV4V4Compression=BI_BITFIELDS;
  info.bV4RedMask=descriptor->red_mask;
  info.bV4GreenMask=descriptor->green_mask;
  info.bV4BlueMask=descriptor->blue_mask;
  info.bV4AlphaMask=descriptor->alpha_mask;
 }
 void* pixels=nullptr;
 auto bitmap=CreateDIBSection(nullptr,reinterpret_cast<BITMAPINFO*>(&info),DIB_RGB_COLORS,&pixels,nullptr,0);
 if (bitmap==nullptr) return false;
 auto hdc=CreateCompatibleDC(nullptr);
 auto previous=SelectObject(hdc,bitmap);
 device_context=hdc;
 this->bitmap=bitmap;
 pixel_bytes=pixels;
 byte_count=info.bV4SizeImage;
 previous_object=previous;
 this->width=width;
 this->height=height;
 this->format=format;
 this->stride=stride;
 switch(this->format) {
 case glyph_format::a8r8g8b8: {
  auto* writer=static_cast<std::uint32_t*>(pixels);
  std::uint32_t opaque_pixel=0xff000000u;
  for (std::int32_t offset=0;offset<byte_count;offset+=4,++writer) {
   *writer=opaque_pixel;
  }
  break;
 }
 case glyph_format::a4r4g4b4: {
  auto* writer=static_cast<std::uint16_t*>(pixels);
  std::uint16_t translucent_pixel=0xf000;
  for (std::int32_t offset=0;offset<byte_count;offset+=2,++writer) {
   *writer=translucent_pixel;
  }
  break;
 }
 default: break;
 }
 return true;
}
}
