#include "SystemProtocol.hpp"
#include "TextLine.hpp"
#include "WindowState.hpp"
#include "TextJob.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "GlyphFontResources.hpp"

namespace th20 {


// The six ASCII callbacks, registered disabled.
std::int32_t ascii_update_callback(void*);
std::int32_t ascii_draw_main_callback(void*);
std::int32_t ascii_draw_transition_callback(void*);
std::int32_t ascii_draw_layer2_callback(void*);
std::int32_t ascii_draw_layer3_callback(void*);
std::int32_t ascii_draw_layer4_callback(void*);

extern template void DiagnosticAllocator::release_referenced_object<JapaneseStrInf>(JapaneseStrInf* const&);

AsciiInf::~AsciiInf() {
    ecl_diagnostic_hint("shutdown AsciiInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    process_chain->remove(transition_draw_node);
    process_chain->remove(layer2_draw_node);
    process_chain->remove(layer3_draw_node);
    process_chain->remove(layer4_draw_node);
    worker.close_and_join();
    current_animation_pool->release_file_slot(2);
    current_animation_pool->release_file_slot(0);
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
    release_glyph_fonts();
}

void AsciiInf::enable() {
    update_node->enable();
    draw_node->enable();
    transition_draw_node->enable();
    layer2_draw_node->enable();
    layer3_draw_node->enable();
    layer4_draw_node->enable();
}

std::int32_t AsciiInf::initialize() {
    const char* filename;
    if (1.1f >= window_state.scale)
        filename = "ascii.anm";
    else if (1.6f >= window_state.scale)
        filename = "ascii_960.anm";
    else
        filename = "ascii1280.anm";
    if (!(animation_file = current_animation_pool->find_or_load_file(2, filename))) {
        report_log_message(&diagnostic_log, "\x83""f\x81""[\x83""^\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\r\n");
        return -1;
    }
    update_node = register_update_disabled(update_priority::ascii, ascii_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::ascii, ascii_draw_main_callback, this);
    transition_draw_node = register_draw_disabled(draw_priority::ascii_transition, ascii_draw_transition_callback, this);
    layer2_draw_node = register_draw_disabled(draw_priority::ascii_layer2, ascii_draw_layer2_callback, this);
    layer3_draw_node = register_draw_disabled(draw_priority::ascii_layer3, ascii_draw_layer3_callback, this);
    layer4_draw_node = register_draw_disabled(draw_priority::ascii_layer4, ascii_draw_layer4_callback, this);
    animation_file->initialize_sprite(&glyph_sprite, 0);
    animation_file->initialize_sprite(&unused_script_sprite, 98);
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
