#include "TextLine.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeFileClearPoolView.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "NativeGlyphFontResources.hpp"

namespace th20 {

extern float native_texture_scale_5b8818;

// These six callback entry points are the native disabled registrations.
std::int32_t ascii_update_callback(void*);
std::int32_t ascii_draw_main_callback(void*);
std::int32_t ascii_draw_transition_callback(void*);
std::int32_t ascii_draw_layer2_callback(void*);
std::int32_t ascii_draw_layer3_callback(void*);
std::int32_t ascii_draw_layer4_callback(void*);

// TextJob is the actual Japanese text job referred to by this list. Its
// owning layout and destructor remain open; do not instantiate release
// against an invented complete type.
template<> void DiagnosticAllocator::release_referenced_object<TextJob>(TextJob* const&);

AsciiInf::~AsciiInf() {
    ecl_diagnostic_hint("shutdown AsciiInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    process_chain->remove(draw_node_1a250);
    process_chain->remove(draw_node_1a254);
    process_chain->remove(draw_node_1a258);
    process_chain->remove(draw_node_1a25c);
    worker.close_and_join();
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(2);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(0);
    current_ascii = nullptr;
    {
        auto& list = jobs;
        auto it = list.begin();
        auto* end = list.end();
        for (; it.differs(end); it.advance()) {
            auto* link = it.get();
            auto& job = link->node_access();
            process_allocator->release_referenced_object(job);
        }
    }
    release_glyph_fonts_4155b0();
}

void AsciiInf::enable() {
    update_node->enable();
    draw_node->enable();
    draw_node_1a250->enable();
    draw_node_1a254->enable();
    draw_node_1a258->enable();
    draw_node_1a25c->enable();
}

std::int32_t AsciiInf::initialize() {
    const char* filename;
    if (1.1f >= native_texture_scale_5b8818)
        filename = "ascii.anm";
    else if (1.6f >= native_texture_scale_5b8818)
        filename = "ascii_960.anm";
    else
        filename = "ascii1280.anm";
    if (!(animation_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(2, filename))) {
        report_log_message(&diagnostic_log, "\x83""f\x81""[\x83""^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    update_node = register_update_disabled(8, ascii_update_callback, this);
    draw_node = register_draw_disabled(102, ascii_draw_main_callback, this);
    draw_node_1a250 = register_draw_disabled(61, ascii_draw_transition_callback, this);
    draw_node_1a254 = register_draw_disabled(84, ascii_draw_layer2_callback, this);
    draw_node_1a258 = register_draw_disabled(75, ascii_draw_layer3_callback, this);
    draw_node_1a25c = register_draw_disabled(85, ascii_draw_layer4_callback, this);
    animation_file->initialize_sprite(&animation_10, 0);
    animation_file->initialize_sprite(&animation_5f4, 98);
    texture_size.x = 2048;
    texture_size.y = 2048;
    return 0;
}

template AsciiInf* DiagnosticAllocator::allocate_object<AsciiInf>(const char*);
template void DiagnosticAllocator::release_object<AsciiInf>(AsciiInf*);

AsciiInf* create_ascii() {
    AsciiInf* ascii = process_allocator->allocate_object<AsciiInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ascii.cpp:111 AsciiInf");
    if (!ascii)
        return nullptr;
    if (ascii->initialize() != 0)
        goto failed;
    return ascii;
failed:
    if (ascii) {
        process_allocator->release_object(ascii);
        ascii = nullptr;
    }
    return nullptr;
}

} // namespace th20
