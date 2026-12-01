# Signed conversion copy-chain frontier

The Ascii queue, grouped-score formatter and signed SDK conversion entries are
now [accepted canonical units](ASCII_SCORE_QUEUE_EXACT.md). Their public
implementations are `src/AsciiTextQueue.cpp` and `src/GroupedScore.cpp`. The
remaining private question is the deeper SDK copy chain, not those eight
complete contributions.

For locked MSVC 19.44.35211 and this Japanese TH20 v1.00a Steamless target,
C++20 emits a 61-byte `_Copy_memmove_n` against the native 72-byte body. C++17
emits 72 bytes, but its `_Copy_n_unchecked4` and `_To_address` are 77/10 bytes
against native 89/19. Both modes reproduce the formatter and signed conversion
contributions. These observations do not establish a language mode for the
whole chain or executable. Review the original helper implementations and
SDK configuration before choosing another bounded probe.

The original C++20 private objects/receipts (`Queue-private`, `Score-private`)
and `Score-cxx17-private` remain in `build/gpt61-ascii-score-queue/`. Their
complete source/include context is retained at
`.analysis/gpt61-ascii-score-queue/context/src/`; no public ABI hypothesis is
pending. `private-proof.log` and `cxx17-proof.log` preserve the earlier results.
Experimental C++17 runs leave acceptance metadata untouched.

The useful failed direct-pointer formatter remains
`.analysis/gpt61-ascii-score-queue/GroupedScore-pointer-tail.cpp`. Current
canonical proof and replay commands, native exports, independent bindings and
accepted extents are documented in the accepted evidence note.
