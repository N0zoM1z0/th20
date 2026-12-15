#include "ReplayRecords.hpp"
#include "ArchiveCrypt.hpp"
#include "ArchiveLzss.hpp"
#include "DiagnosticAllocator.hpp"
#include "EclDiagnostic.hpp"
#include "GameFileIo.hpp"
#include "GameResourceIo.hpp"
#include "WindowState.hpp"
#include <cstring>
#include <filesystem>

namespace th20 {
bool game_file_exists_4107a0(const char* filename);
std::int32_t open_game_input_cp932_410cf0(const char* filename);
void* read_game_input_bytes_410990(std::uint32_t length);

void ReplayStageSlot::reset_cursors() {
    button_cursor = buttons;
    auxiliary_cursor = auxiliary;
    field_14 = -1;
}

} // namespace th20

using namespace th20;

std::int32_t ReplayInf::read_file(const char* filename) {
    strcpy_s(field_260, sizeof(field_260), filename);
    std::filesystem::path path(window_state.user_data_directory);
    path /= "replay";
    path /= filename;
    const auto narrow = path.string();
    const char* full_path = narrow.c_str();
    std::uint8_t* packed = nullptr;
    if (!session.flag5_value()) {
        if (!game_file_exists_4107a0(full_path)) goto failed;
        if (open_game_input_cp932_410cf0(full_path)) goto failed;
        header = static_cast<ReplayFileHeaderInf*>(read_game_input_bytes_410990(sizeof(ReplayFileHeaderInf)));
        if (header->magic != 0x72303274 || header->version != 1 ||
            header->header_size != sizeof(ReplayFileHeaderInf) || header->summary_size != sizeof(ReplayInfo) ||
            header->stage_size != sizeof(ReplayStageDataHeaderInf)) {
            ecl_diagnostic_hint("Attention : リプレイファイルのバージョンが違います\n");
            close_game_output();
            goto failed;
        }
        packed = static_cast<std::uint8_t*>(read_game_input_bytes_410990(header->packed_size));
        close_game_output();
    } else {
        std::int32_t resource_size;
        header = reinterpret_cast<ReplayFileHeaderInf*>(read_game_resource(filename, &resource_size, 0));
        packed = reinterpret_cast<std::uint8_t*>(&header[1]);
    }
    decoded_data = static_cast<std::uint8_t*>(process_allocator->allocate_bytes(header->unpacked_size,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:708 ReplayFrameDataInf"));
    archive_decrypt(packed, header->packed_size, 0x5c, 0xe1, 0x400, header->packed_size);
    archive_decrypt(packed, header->packed_size, 0x7d, 0x3a, 0x100, header->packed_size);
    archive_decompress(packed, header->packed_size, decoded_data, header->unpacked_size);
    summary = reinterpret_cast<ReplayInfo*>(decoded_data);
    {
        auto* state = reinterpret_cast<ReplayStageDataHeaderInf*>(&summary[1]);
        for (std::int32_t i = 0; i < (summary->recorded_stage_count >= 8 ? 6 : summary->recorded_stage_count); ++i) {
            stages[state->stage_number].state = state;
            stages[state->stage_number].buttons = reinterpret_cast<ReplayButtonSample*>(&state[1]);
            auto* buttons = reinterpret_cast<std::uint8_t*>(stages[state->stage_number].buttons);
            const auto button_bytes = state->button_count * sizeof(ReplayButtonSample);
            auto* auxiliary = buttons + button_bytes;
            stages[state->stage_number].auxiliary = auxiliary;
            state = reinterpret_cast<ReplayStageDataHeaderInf*>(reinterpret_cast<std::uint8_t*>(state) +
                state->stream_size + sizeof(ReplayStageDataHeaderInf));
        }
    }
    if (!session.flag5_value()) {
        TH20_RELEASE_BYTES_AND_RESET(packed);
    }
    return 0;
failed:
    return -1;
}
