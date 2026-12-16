# Ascii submission and grouped-score formatting

The complete Ascii text submission protocol and grouped-score formatter match
through eight canonical units, totaling 4,166 compared bytes. The three Ascii
methods contribute 759 authored code bytes. The generic formatter's origin
remains pending; four signed conversion functions are pinned SDK library code.

| Entry | Maintained implementation | Code / complete contribution |
| --- | --- | ---: |
| `0x0046CA40` | `AsciiInf::enqueue_text` | 467 / 496 bytes |
| `0x0046D090` | `AsciiInf::enqueue_shadow` | 220 / 220 bytes |
| `0x0046CC30` | `AsciiInf::render_character` | 72 / 72 bytes |
| `0x00453500` | `format_grouped_score` | 1,462 / 1,462 bytes |
| `0x004524F0` | SDK signed int32 conversion backend | 659 / 728 bytes |
| `0x004527D0` | SDK signed int64 conversion backend | 1,023 / 1,092 bytes |
| `0x00459210` | SDK int32 `to_chars` entry | 46 / 46 bytes |
| `0x00459240` | SDK int64 `to_chars` entry | 50 / 50 bytes |

## Native submission protocol

Fonts 10/6/7/12 submit shadow fonts 11/8/9/13 before the main row. Shadow
submission requires two free rows, copies the current text to the next row,
saves color/font, recursively submits the shadow, then restores those two
properties. With one row remaining, the main text is still submitted without
a shadow. The main submission copies position before scaling all three lanes,
then copies the observed properties in order. Row `field_120` remains untouched.
The complete enqueue contribution includes one alignment byte and all seven
switch pointers. Character submission writes the byte and terminator through
the existing next-buffer helper, including its full-queue scratch fallback.

The formatter preserves signed 64-bit arithmetic, the second range's int32
conversion, the top-group remainder and the original unchecked conversion
result. It inserts decimal placeholders arithmetically, then overwrites their
positions with commas. `buffer[result.ptr - &buffer[0] - 4]` reproduces the
native instruction sequence. Direct `result.ptr[-4]` indexing emits a
1,372-byte candidate, 90 bytes shorter; the failed source is retained as
`.analysis/gpt61-ascii-score-queue/GroupedScore-pointer-tail.cpp`.

## Independent bindings and validation

The target is the locked Japanese TH20 v1.00a Steamless executable. Public
sources are `src/AsciiTextQueue.cpp` and `src/GroupedScore.cpp`, built with
MSVC 19.44.35211 and `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`. Canonical products are `build/gpt61-ascii-score-queue/Queue.obj`
and `Score.obj`, with their fresh receipts.

Attested native exports are retained under `.analysis/gpt61-ascii-score-queue/`:
`native.asm`, `shadow.asm`, `shadow.c`, `charconv64.asm`, `library.asm` and
`entry.asm`. The unsigned conversion peer in
`.analysis/gpt61-front-draw/charconv-peer.c` independently establishes the
shared copy-helper interface and digit storage. Existing canonical roles bind
the actual Ascii helpers, position scale and integer runtime members. The
full nonrelocated range-verifier body and 36-byte digit array uniquely identify
their storage. Switch labels use their own COFF section offsets.

`prove.py --canonical` checks complete contributions, exported instruction
heads, internal branches and native HIGHLOW sets. `prove_library.py` additionally
checks both complete 39/42-byte noexcept handlers and their shared 36-byte
FuncInfo at `0x005A91B8`; handler bindings do not come from the parent fields
under comparison. The two backends include all dispatch tables and alignment.

The two new declarations in `TextLine.hpp` affect 79 old units in 14 captured
providers. All **87/87 affected-only canonical comparisons pass from 16 fresh
providers**. Every old provider retains its complete runtime sections and
relocation roles. The affected VM frontier retains all 39,764 candidate bytes
and 719 relocation roles; seven other frontier closures are unchanged.
Evidence is in `replay.log`, `canonical-proof.log`, `products-check.log` and
`frontier-recheck.log` under the same private evidence directory. No whole-graph
replay was needed.

The deeper SDK copy chain remains nonexact. The isolated C++17/20 experiments
and their useful differences are described in the
[copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md). Neither language
mode has been established for the whole chain or executable.
