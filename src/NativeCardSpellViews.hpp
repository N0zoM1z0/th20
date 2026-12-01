#pragma once
#include <cstdint>
namespace th20 {
// Non-owning views of the Card UI and individual spell records.
struct NativeCardUiDirtyView {
    void mark_finished_4883a0();
};
struct NativeSpellRecordView {
    void increment_capture_488510(std::int32_t kind);
    void increment_attempt_488590(std::int32_t kind);
};
struct NativeSpellRecordArrayView {
    NativeSpellRecordView* record_486e10(std::int32_t index);
};
}
