# Private Ascii queue and grouped-score candidates

The current private candidates reproduce the complete Ascii submission protocol
and grouped-score formatter. They have not been promoted to `src/`, configured
as canonical units or entered into the acceptance ledgers. The accepted native
checkpoint remains the Front enable implementation.

| Entry | Candidate | Code / complete contribution |
| --- | --- | ---: |
| `0x0046CA40` | `AsciiInf::enqueue_text` | 467 / 496 bytes |
| `0x0046D090` | `AsciiInf::enqueue_shadow` | 220 / 220 bytes |
| `0x0046CC30` | `AsciiInf::render_character` | 72 / 72 bytes |
| `0x00453500` | `format_grouped_score` | 1,462 / 1,462 bytes |
| `0x004524F0` | SDK signed int32 conversion backend | 659 / 728 bytes |
| `0x004527D0` | SDK signed int64 conversion backend | 1,023 / 1,092 bytes |
| `0x00459210` | SDK int32 `to_chars` entry | 46 / 46 bytes |
| `0x00459240` | SDK int64 `to_chars` entry | 50 / 50 bytes |

All eight private contributions, totaling 4,166 bytes, pass complete byte and
relocation comparisons against the locked Japanese v1.00a Steamless target.
The conversion backends also pass their full 39/42-byte handlers and shared
36-byte noexcept FuncInfo checks. These are private results, not new exact
credit. The generic grouped formatter's authored/library origin remains pending;
the four conversion functions are identified SDK implementations.

## Behavior and useful findings

The enqueue contribution includes one alignment byte and all seven switch
pointers after its 467-byte code body. Fonts 10/6/7/12 select shadow fonts
11/8/9/13. Shadow submission copies the current text to the next row, saves
color/font, recursively submits the shadow, and restores those two properties.
It requires two free rows. With only one row remaining, the main text is still
submitted without a shadow. Position is copied before scaling all three lanes.
The native `field_120` row word is retained; the remaining observed properties
are copied in their original order.

The grouped formatter preserves signed 64-bit arithmetic, the int32 conversion
in its second range, the top-group remainder, and the original lack of an
error-code check. It inserts decimal placeholders arithmetically and overwrites
their positions with commas. Buffer indexing of the form
`buffer[result.ptr - &buffer[0] - 4]` reproduces the native sequence. Direct
`result.ptr[-4]` indexing produces a 1,372-byte candidate, 90 bytes shorter.
That useful failed source is retained as `GroupedScore-pointer-tail.cpp`.

## Retained inputs and next action

Working files are under `.analysis/gpt61-ascii-score-queue/`. The complete
private include context remains in `context/src/`; the two implementations are
`AsciiTextQueue.cpp` and `GroupedScore.cpp`. Its private `TextLine.hpp` adds
only `enqueue_shadow` and `render_character` declarations. Do not discard or
silently overwrite these drafts during continuation.

`private-proof.log` records the C++20 comparison. `native.asm`, `shadow.asm`,
`charconv64.asm`, `library.asm`, `entry.asm` and `shadow.c` retain the attested
native exports. `probe.py`, `prove_library.py` and `prove.py` hold the comparison
recipes and independent bindings. Objects and their original receipts are in
`build/gpt61-ascii-score-queue/`: `Queue-private`, `Score-private` and
`Score-cxx17-private` pairs.

Both sources use locked MSVC 19.44.35211 and the usual `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc` profile. The working proposal uses C++20.
The isolated Score source also compiles under C++17 and retains the same eight
complete matches. Its deeper copy chain differs: C++20 emits 61-byte
`_Copy_memmove_n` versus native 72; C++17 emits 72, but its
`_Copy_n_unchecked4` and `_To_address` are 77/10 bytes versus native 89/19.
This does not establish one language mode for the entire chain or executable.
Keep the mode experiment separate from acceptance.

Resume by reviewing these sources and regenerating the C++20 proposal with
`nice -n 15 scripts/repo-python .analysis/gpt61-ascii-score-queue/prove.py`.
Experimental C++17 runs no longer write acceptance fragments; the earlier
misleading experimental fragments were removed. Then promote the reviewed
source/declarations, derive the actual TextLine include closure, perform fresh
canonical builds and complete comparisons, and register origins and exactness
separately. No canonical replay or ledger update has been done for this batch.
