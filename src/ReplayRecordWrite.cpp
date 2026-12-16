#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "ArchiveCrypt.hpp"
#include "ArchiveLzss.hpp"
#include "DiagnosticAllocator.hpp"
#include "GameFileIo.hpp"
#include "FPSInf.hpp"
#include "WindowState.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>

namespace th20 {
extern const char* player_names[];
extern const char* difficulty_names[];

struct ReplayUserBlock {
    std::uint32_t magic;
    std::uint32_t size;
    std::uint8_t kind;
    void initialize();
};

void ReplayUserBlock::initialize() { magic = replay_user_block_magic; }

} // namespace th20

using namespace th20;

float FPSInf::replay_slowdown() {
    return 100.0f - static_cast<float>(presented_frame_total / expected_frame_total) * 100.0f;
}


std::int32_t ReplayInf::save(const char* filename, const char* name, std::int32_t, std::int32_t finish_input) {
    std::int32_t first_stage = 0;
    std::int32_t last_stage = 0;
    strcpy_s(summary->name, 9, name);
    for (std::int32_t i = static_cast<std::int32_t>(std::strlen(name)); i < 8; ++i) {
        summary->name[i] = ' ';
    }
    if (!(replay_flags.bits & replay_flag::finalized) && finish_input) {
        if (active_input->node_value()->append_buttons(0xffff, 0xffff, 0xffff)) {
            active_input = append_chunk(recording_index);
        }
    }
    std::int32_t size = sizeof(ReplayInfo);
    std::int32_t stage_count = 0;
    for (std::int32_t i = 0; i < 8; ++i) {
        if (!recorded_states[i]) continue;
        if (!first_stage) first_stage = i;
        last_stage = i;
        if (!(replay_flags.bits & replay_flag::finalized)) recorded_states[i]->stream_size = 0;
        size += sizeof(ReplayStageDataHeaderInf);
        auto* link = input_heads[i].next_value();
        while (link) {
            size += link->node_value()->serialized_size();
            if (!(replay_flags.bits & replay_flag::finalized)) {
                recorded_states[i]->stream_size += link->node_value()->serialized_size();
                recorded_states[i]->button_count += link->node_value()->button_count();
            }
            link = link->next_value();
        }
        ++stage_count;
    }
    summary->recorded_stage_count = stage_count;
    summary->score = session.current_score();
    summary->slowdown = current_fps->replay_slowdown();

    auto* staging = static_cast<std::uint8_t*>(process_allocator->allocate_bytes(size,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:530 void"));
    size = 0;
    std::memcpy(staging + size, summary, sizeof(ReplayInfo));
    size += sizeof(ReplayInfo);
    for (std::int32_t i = 0; i < 8; ++i) {
        if (!recorded_states[i]) continue;
        std::memcpy(staging + size, recorded_states[i], sizeof(ReplayStageDataHeaderInf));
        size += sizeof(ReplayStageDataHeaderInf);
        auto* link = input_heads[i].next_value();
        ReplayRecDataInf* chunk;
        while (link) {
            chunk = link->node_value();
            std::memcpy(staging + size, &chunk->buttons[0], chunk->buttons_size());
            size += chunk->buttons_size();
            link = link->next_value();
        }
        link = input_heads[i].next_value();
        while (link) {
            chunk = link->node_value();
            std::memcpy(staging + size, &chunk->auxiliary[0], chunk->auxiliary_size());
            size += chunk->auxiliary_size();
            link = link->next_value();
        }
    }
    std::int32_t packed_size;
    auto* packed = archive_compress(staging, size, &packed_size);
    TH20_RELEASE_BYTES_AND_RESET(staging);
    archive_encrypt(packed, packed_size, 0x7d, 0x3a, 0x100, packed_size);
    archive_encrypt(packed, packed_size, 0x5c, 0xe1, 0x400, packed_size);
    header->unpacked_size = size;
    header->packed_size = packed_size;
    header->user_data_offset = header->packed_size + sizeof(ReplayFileHeaderInf);
    {
        std::filesystem::path path(window_state.user_data_directory);
        path /= "replay";
        path /= filename;
        const auto narrow = path.string();
        const auto* output = narrow.c_str();
        open_game_output(output);
        write_game_output(header, sizeof(ReplayFileHeaderInf));
        write_game_output(packed, packed_size);
        TH20_RELEASE_BYTES_AND_RESET(packed);
    }

    auto* user_bytes = static_cast<char*>(process_allocator->allocate_bytes(0xffff,
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:585 char"));
    std::memset(user_bytes, 0, 0xffff);
    auto* user = reinterpret_cast<ReplayUserBlock*>(user_bytes);
    user->initialize();
    user->kind = replay_user_block::information;
    char* out = reinterpret_cast<char*>(&user[1]);
    out += sprintf_s(out, 60000, "%s リプレイファイル情報\r\n", "東方錦上京");
    out += sprintf_s(out, 60000, "Version %s\r\n", "1.00c");
    out += sprintf_s(out, 60000, "Name %s\r\n", summary->name);
    std::tm time{};
    localtime_s(&time, &summary->timestamp);
    out += sprintf_s(out, 60000, "Date %.2d/%.2d/%.2d %.2d:%.2d\r\n",
        time.tm_year % 100, time.tm_mon + 1, time.tm_mday, time.tm_hour, time.tm_min);
    out += sprintf_s(out, 60000, "Chara %s\r\n", player_names[summary->character * 9 + summary->shot[0]]);
    out += sprintf_s(out, 60000, "Rank %s\r\n", difficulty_names[summary->difficulty]);
    if (summary->stage > 7) {
        if (first_stage == stage_number::extra) out += sprintf_s(out, 60000, "Extra Stage Clear\r\n");
        else out += sprintf_s(out, 60000, "Stage All Clear\r\n");
    } else if (first_stage == last_stage) {
        if (first_stage == stage_number::extra) out += sprintf_s(out, 60000, "Extra Stage\r\n");
        else out += sprintf_s(out, 60000, "Stage %d\r\n", first_stage);
    } else {
        out += sprintf_s(out, 60000, "Stage %d ～ %d\r\n", first_stage, last_stage);
    }
    out += sprintf_s(out, 60000, "Score %llu\r\n", summary->score);
    out += sprintf_s(out, 60000, "Slow Rate %2.2f\r\n", summary->slowdown);
    ++out;
    if ((out - user_bytes) % 4) out += 4 - (out - user_bytes) % 4;
    user->size = out - user_bytes;
    write_game_output(user_bytes, out - user_bytes);

    std::memset(user_bytes, 0, 0xffff);
    user = reinterpret_cast<ReplayUserBlock*>(user_bytes);
    user->initialize();
    user->kind = replay_user_block::comment;
    out = reinterpret_cast<char*>(&user[1]);
    out += sprintf_s(out, 60000, "コメントを書けます");
    ++out;
    if ((out - user_bytes) % 4) out += 4 - (out - user_bytes) % 4;
    user->size = out - user_bytes;
    write_game_output(user_bytes, out - user_bytes);
    TH20_RELEASE_BYTES_AND_RESET(user_bytes);
    close_game_output();
    replay_flags.bits |= replay_flag::finalized;
    return 0;
}
