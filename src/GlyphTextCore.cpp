// GDI text renderer (0x00415830): draws text into a glyph canvas and queues
// the upload to a D3D texture.
#include "TextProtocol.hpp"
#include "GlyphRenderJob.hpp"
#include "GlyphTextCore.hpp"
#include "GlyphFontResources.hpp"
#include "GlyphTaskListAccess.hpp"
#include "GlyphTaskQueue.hpp"
#include "AflDIB.hpp"
#include "AflDIB.hpp"
#include "LockRegistry.hpp"
#include "DiagnosticAllocator.hpp"
#include <windows.h>
#include <array>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <functional>
#include <memory>
#include <mutex>
#include <utility>
namespace th20 {
extern std::uint8_t meiryo_available;
extern float next_glyph_outline_scale;

// Instantiated in GlyphCanvasAllocate73.cpp.
extern template AflDIB* DiagnosticAllocator::allocate_object<
    AflDIB>(const char*);


TextExtent __cdecl render_gdi_text(
    const TextRect* transform, std::int32_t horizontal_offset,
    std::int32_t text_color_word, std::uint32_t outline_color, const char* formatted,
    IDirect3DBaseTexture9* texture, std::int32_t font, std::int32_t align,
    std::int32_t is_special, std::uint8_t* completion_flag,
    std::function<void()> callback) {
    std::lock_guard<std::recursive_mutex> raster_guard(process_locks.slot(0x12));
    HFONT selected_font=glyph_fonts[font];
    float outline_radius=2.0f;
    std::int32_t baseline=2;
    auto* canvas=process_allocator->allocate_object<AflDIB>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\grpfont.cpp:920 AflDIB");
    // Outline radius and baseline per font 0..21. Cases 1/2/3, 4/5, 14/15,
    // 16/17 and 20/21 stay separate even where their values coincide.
    switch (font) {
      case glyph_font::gothic_24px: case glyph_font::gothic_66px: case glyph_font::gothic_bold_48px: default:
        outline_radius=2.0f; baseline=3; break;
      case glyph_font::gothic_30px:
        outline_radius=2.0f; baseline=3; break;
      case glyph_font::gothic_36px:
        outline_radius=2.0f; baseline=3; break;
      case glyph_font::gothic_42px:
        outline_radius=2.0f; baseline=3; break;
      case glyph_font::gothic_48px:
        outline_radius=2.5f; baseline=3; break;
      case glyph_font::gothic_54px:
        outline_radius=2.5f; baseline=3; break;
      case glyph_font::gothic_60px: case glyph_font::gothic_72px:
        outline_radius=3.0f; baseline=3; break;
      case glyph_font::gothic_90px:
        outline_radius=3.5f; baseline=3; break;
      case glyph_font::gothic_96px:
        outline_radius=4.0f; baseline=4; break;
      case glyph_font::system_default: case glyph_font::mincho_bold_32px:
        outline_radius=2.0f; baseline=6; break;
      case glyph_font::mincho_bold_40px:
        outline_radius=3.0f; baseline=6; break;
      case glyph_font::mincho_bold_48px:
        outline_radius=3.0f; baseline=6; break;
      case glyph_font::mincho_bold_60px:
        outline_radius=4.0f; baseline=6; break;
      case glyph_font::mincho_bold_64px:
        outline_radius=4.0f; baseline=6; break;
      case glyph_font::gothic_15px: case glyph_font::gothic_15_alternate:
        outline_radius=2.0f; baseline=2; break;
      case glyph_font::mincho_bold_15px:
        outline_radius=3.0f; baseline=7; break;
      case glyph_font::mincho_bold_15_alternate:
        outline_radius=3.0f; baseline=7; break;
    }
    outline_radius*=next_glyph_outline_scale;
    next_glyph_outline_scale=1.0f;

    wchar_t unicode[258];
    std::memset(unicode,0,0x202);
    MultiByteToWideChar(932,0,formatted,-1,unicode,0x100);
    const std::int32_t bitmap_width=(transform->right-transform->left)
                                  +3+static_cast<std::int32_t>(outline_radius);
    const std::int32_t bitmap_height=(transform->bottom-transform->top)
                                   +3+static_cast<std::int32_t>(outline_radius);
    canvas->ensure_format(bitmap_width,bitmap_height+6,0x15);
    HDC dc=static_cast<HDC>(canvas->canvas_dc());
    HGDIOBJ previous=SelectObject(dc,selected_font);
    // text_color_word is the GDI text color; outline_color is the glyph
    // mask outline color.
    const std::uint8_t red=static_cast<std::uint8_t>((static_cast<std::uint32_t>(text_color_word)>>16)&0xffu);
    const std::uint8_t green=static_cast<std::uint8_t>((static_cast<std::uint32_t>(text_color_word)>>8)&0xffu);
    const std::uint8_t blue=static_cast<std::uint8_t>(static_cast<std::uint32_t>(text_color_word)&0xffu);
    const COLORREF text_color=RGB(red,green,blue);
    SetBkMode(dc,TRANSPARENT);
    const std::int32_t char_count=static_cast<std::int32_t>(std::wcslen(unicode));
    SIZE extent;
    GetTextExtentPoint32W(dc,unicode,char_count,&extent);

    if (align==0) {
        // Advance the argument itself once before drawing.
        horizontal_offset += 2;
        SetTextColor(dc,text_color);
        if (is_special!=0) {
            TextOutW(dc,horizontal_offset,baseline,unicode,char_count);
            canvas->composite_glyph_mask(bitmap_height+6,0,bitmap_width,
                                                outline_color,outline_radius);
        }
        TextOutW(dc,horizontal_offset,baseline,unicode,char_count);
    } else {
        std::int32_t px=horizontal_offset;
        wchar_t single_character[2]{};
        SetTextColor(dc,text_color);
        if (is_special!=0) {
            for(std::int32_t k=0;k<char_count;++k) {
                single_character[0]=unicode[k];
                single_character[1]=0;
                TextOutW(dc,px,baseline,single_character,1);
                px+=align;
            }
            canvas->composite_glyph_mask(bitmap_height+6,0,bitmap_width,
                                                outline_color,outline_radius);
        }
        px=horizontal_offset;
        for(std::int32_t k=0;k<char_count;++k) {
            single_character[0]=unicode[k];
            single_character[1]=0;
            TextOutW(dc,px,baseline,single_character,1);
            px+=align;
        }
    }
    SelectObject(dc,previous);
    canvas->invert_alpha(bitmap_height+6,0,bitmap_width,0);
    SelectObject(dc,previous);
    {
        std::lock_guard<std::recursive_mutex> submit_guard(process_locks.slot(0x13));
        TextRect source_rectangle=*transform;
        TextRect pixel_rectangle{
            0,0,source_rectangle.right-source_rectangle.left,
            source_rectangle.bottom-source_rectangle.top};
        if(pixel_rectangle.right>0x400)pixel_rectangle.right=0x400;
        if(meiryo_available && font!=glyph_font::gothic_15_alternate && font!=glyph_font::gothic_15px) {
            // Shift the existing rectangle down by six.
            pixel_rectangle.top+=6;
            pixel_rectangle.bottom+=6;
        }
        // The upload task sets *completion_flag when it finishes. The game
        // passes the canvas through std::addressof before capturing it. The
        // job converts implicitly to the queued std::function; both
        // temporaries die at the end of this statement.
        reinterpret_cast<GlyphTaskListAccess*>(&glyph_task_queue)
            ->push_back(GlyphRenderJob{
                *std::addressof(canvas),texture,source_rectangle,pixel_rectangle,
                completion_flag,callback});

    }
    // Return the measured SIZE in EDX:EAX.
#if defined(_M_IX86)
    static_assert(sizeof(SIZE)==sizeof(TextExtent));
#endif
    return *reinterpret_cast<const TextExtent*>(&extent);
}
} // namespace th20
