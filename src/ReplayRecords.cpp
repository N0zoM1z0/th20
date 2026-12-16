#include "ReplayRecords.hpp"
namespace th20 {
ReplayFileHeaderInf::ReplayFileHeaderInf()
    : magic(replay_file_magic), version(1), reserved_after_version(0), reserved_middle_byte(0), reserved_before_user_data_offset(0),
      user_data_offset(0), unchecked_constant(0x100), reserved_after_constant(0), reserved_first_trailing_byte(0), reserved_second_trailing_byte(0),
      padding_before_header_size{}, header_size(0), summary_size(0), stage_size(0), packed_size(0),
      unpacked_size(0) {}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::capture_session(std::int32_t stage_code) {
    std::time(&summary->timestamp);
    summary->stage = stage_code != 0 ? stage_code + 7 : session.clamped_stage();
    return 0;
}
