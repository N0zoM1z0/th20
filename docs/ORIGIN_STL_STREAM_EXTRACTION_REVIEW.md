# MSVC narrow stream extraction and buffer lifetimes

StoneMenu, music-comment and trophy loaders use the same original `basic_istringstream<char>` lifetime and narrow `getline` path. The native constructor installs the original stream and virtual-base tables around its embedded string buffer. `getline` widens the delimiter, binds the stream-buffer guard, extracts into the actual PMR string and preserves the original state bits. The stream-buffer helpers keep separate get and put cursors; the large reads and writes fall back to the original virtual slots when the buffer is exhausted.

Original RTTI binds the shared `basic_streambuf` and `basic_stringbuf` slots. Two virtual-base adjustors lead to the generated deleting bodies. Their original sizes are 96 and 168 bytes respectively; the little adjustor thunks are linked entry paths, not additional ledger candidates. The locale and error paths bind the original `ctype` facet, stream category, and `bad_cast` and `ios_base::failure` throw metadata.

The four original catch-all funclets and their continuation addresses are part of their respective candidate extents. The PE confirms each catch map and return-address relocation. Ghidra omits the catch funclets from the main listings, so the review independently decodes their ranges and checks that no other direct edge or relocation enters them. The linked unwind paths bind the buffer guard, locale temporaries and partial stream construction.

The 86 decisions cover 7,811 primary bytes and 667 further alignment bytes. The per-entry operands, scopes and full boundaries are checked in `.analysis/origin-boundary/stl-stream-extraction/`.
