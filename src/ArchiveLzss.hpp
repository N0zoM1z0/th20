#pragma once

#include <cstdint>

namespace th20 {

// Dictionary ring shared by compression and decompression.
extern std::uint8_t archive_dictionary[8192];

struct ArchiveLzssNode {
    std::int32_t parent, left, right;
};
extern ArchiveLzssNode archive_lzss_nodes[8193];
static_assert(sizeof(ArchiveLzssNode) == 12);

// Input must have a readable guard byte after size, and the decoded tokens
// must fit the output. A null output allocates storage, released with
// release_bytes(). The ring persists across calls; only the cursor resets to 1.
std::uint8_t* archive_decompress(const std::uint8_t* compressed, std::int32_t size,
    std::uint8_t* output, std::int32_t output_size);

// Returns a malloc-owned buffer of twice the input size. On failure
// output_size and the shared ring/tree are untouched; on success they are
// reset and output_size counts whole bytes only (the final partial byte is
// dropped). With zero-length input the terminator can overrun the buffer.
std::uint8_t* archive_compress(const std::uint8_t* data, std::int32_t size,
    std::int32_t* output_size);

void archive_lzss_reset();
void archive_lzss_set_root(std::int32_t index);
std::int32_t archive_lzss_insert(std::int32_t index, std::int32_t* match);
std::int32_t archive_lzss_predecessor(std::int32_t index);
void archive_lzss_unlink(std::int32_t previous, std::int32_t replacement);
void archive_lzss_replace(std::int32_t previous, std::int32_t replacement);
void archive_lzss_remove(std::int32_t index);

} // namespace th20
