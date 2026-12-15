#include "ReplayRecords.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
ReplayButtonSample::ReplayButtonSample() : first(0), second(0), third(0) {}

ReplayRecDataInf::ReplayRecDataInf() : auxiliary{}, button_cursor(nullptr), auxiliary_cursor(nullptr) {
    button_cursor = &buttons[0];
    auxiliary_cursor = &auxiliary[0];
    link.initialize(this);
}

std::int32_t ReplayRecDataInf::append_buttons(std::uint16_t first, std::uint16_t second, std::uint16_t third) {
    button_cursor->first = first;
    button_cursor->second = second;
    button_cursor->third = third;
    ++button_cursor;
    return button_cursor - &buttons[0] >= 36000 ? 1 : 0;
}

std::int32_t ReplayRecDataInf::button_count() {
    return button_cursor - &buttons[0];
}

std::int32_t ReplayRecDataInf::buttons_size() {
    return (button_cursor - &buttons[0]) * sizeof(ReplayButtonSample);
}

std::int32_t ReplayRecDataInf::auxiliary_size() {
    return auxiliary_cursor - &auxiliary[0];
}

std::int32_t ReplayRecDataInf::serialized_size() {
    return (button_cursor - &buttons[0]) * sizeof(ReplayButtonSample) + (auxiliary_cursor - &auxiliary[0]);
}

template<> IntrusiveLink<ReplayRecDataInf>* IntrusiveLink<ReplayRecDataInf>::back() {
    IntrusiveLink<ReplayRecDataInf>* link = this;
    while (link->next_value()) link = link->next_value();
    return link;
}

template<> void IntrusiveLink<ReplayRecDataInf>::append(IntrusiveLink<ReplayRecDataInf>* chunk) {
    back()->insert_after(chunk);
}

} // namespace th20

using namespace th20;

IntrusiveLink<ReplayRecDataInf>* ReplayInf::append_chunk(std::int32_t stage_index) {
    auto* chunk = process_allocator->allocate_object<ReplayRecDataInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.h:140 ReplayRecDataInf");
    input_heads[stage_index].append(&chunk->link);
    ++chunk_count;
    return &chunk->link;
}
