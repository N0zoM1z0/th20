#include "ProgressRecords.hpp"
namespace th20 {
ProgressRecordHeader::ProgressRecordHeader()
    : magic(0), version(0), checksum(0), size(0) {}
PracticeScore::PracticeScore()
    : score(0), cleared(0), reached(0), padding_after_reached{} {}
bool PracticeScore::available() const {
    return reached != 0 || cleared != 0;
}
} // namespace th20
