# Replay record writer

`th20::ReplayRecord::save` (`0x00509280`) matches all 2,844 code bytes and
109 relocations under the pinned MSVC 19.44 x86 `/Od /Ob0 /GS /sdl /fp:precise`
profile. The directory and narrow-string destructors contribute another 63
text bytes and 52 bytes of EH metadata. The Japanese user-block strings are
original CP932 file contents, including the embedded version `1.00c`.

A replay task has two different stage collections. The writer uses the eight
record pointers at `+0x20` and the eight intrusive input heads at `+0x40`;
the replay browser uses the eight `0x2c`-byte playback slots at `+0xe8`.
The writer copies the 256-byte summary and a `0x2a0`-byte state for each
recorded stage. Within a stage it writes all six-byte button samples before
writing any auxiliary bytes. It stores both the compressed and uncompressed
lengths, applies two encryption passes, writes the header and compressed
payload, then appends two aligned `USER` chunks outside that payload.

On the first save, bit 0 at `+0x25c` is clear; the writer finalizes stream sizes
and counts, and the pause caller can request an all-ones input terminator.
Repeated saves preserve the existing counters. The start-stage scan uses zero
as its not-yet-set value, as in the native body. The button and auxiliary
streams each have a 36,000-entry bank and a typed cursor. The queue has no tail
slot; append walks the links. Those layouts reproduce the input allocator's
`/sdl` preclear and its deallocation funclet (52 text and 44 metadata bytes).
The two array accessors and the folded zeroing helper also match.

The chunk constructor matches, but the separate compiler-emitted button-array
constructor at `0x005072D0` is open: MSVC emits its 36-byte call sequence
without the original cookie/EH wrapper. Changing `/EHsc` to `/EHs` or `/EHa`
did not recover it. No coverage is credited to that compiler body. The
reader and ReplayInf virtual lifetime remain separate work.

Evidence: `.analysis/gpt62-replay-write/{owner.c,chunk.c,write.tsv,bind.py,owned.py}`
and the caller traces in [Title replay-save update](TITLE_REPLAY_SAVE.md).
