# Front callback and resource enable protocol

`FrontInf::enable()` at `0x004B5BB0` reproduces all 1,647 bytes, 457 instruction
heads and 84 independently bound relocations. Four supporting heads bring
the new complete comparison scope to 1,829 bytes across five units. The Front
entry and its handle cleanup contribute 1,719 authored bytes; the spawn and
profile forwarders retain pending origins.

## Actual owner behavior

The entry explicitly enables TaskInfo's update/draw callbacks, then the
separate secondary draw node at `+0x150`. It creates handle `+0x13C` only when
its value is zero. A null first progress pointer gates all three creation
loops: seven flag-4 Front animations with scripts `32..38`, seven with scripts
`40..46`, and two ordinary Ascii animations with scripts `2..3`. The returned
handles and borrowed Animation pointers occupy separate existing arrays.

Each Ascii animation clears flag zero recursively, then clears its own
two-bit viewport-placement mode at Animation `+0x4A3`. A reference to the
existing byte-bitfield owner preserves the native address snapshot and byte
write. The progress updates retain their original right-to-left getter
evaluation and mutating clamp calls; no live record lookup is cached.

The message animation is conditional on Graphics `+0xB0C` differing from eight,
Session flag five being clear, and Session `+0x70` not being two. A separate
flag-five path creates Front script 110. Handle `+0x90` independently creates
script 100 when zero.

The conditional marker uses the actual clamped Session `field_1f4`, Game restart
state, continue count and Front bit 13. Its position is
`(0, player_motion_parameter_10 * 2 - 80, 0)`. The original default Vector3
construction, individual lane writes and handle position call remain intact.
Bit 13 is cleared only on this marker path.

Nonzero loading mode creates the `mode + 69` handle, sends its mode-three
cancellation and requests StoneMenu transition one. The full native menu
callee at `0x0051A0B0` corroborates its real owner and `void(int32)` interface:
mode one resets the existing age Timer and selects state six. Its complete
1,490-byte implementation remains separate work.

The final handles use scripts `mode + 75` and `profile_kind + 101`. The entry
then resets Front `+0x180`, each boss panel's `+0x4C` word, and handle `+0x104`.
The complete 72-byte cleanup tests the handle value, calls the genuine cancel
bridge and explicitly assigns zero. It does not substitute a handle resolver
or omit the assignment after cancellation.

## Distinct support paths and complete comparison

The 57-byte AnimationFile wrapper takes an explicit layer and uses **flag 4**.
It shares the existing full spawn implementation with the older 55-byte
flag-4 wrapper, which fixes layer to `-1`. The native push of four and the
complete wrapper establish this independently of the parent caller.

The 34-byte Session profile path uses the live primary Context and a distinct
19-byte PlayerRecord forwarder to the existing `+0x08` getter. It is separate
from the already accepted Session path that calls that getter directly.
Both return full signed integers through EAX; Ghidra's inferred void results
are contradicted by the complete consumer's script-index arithmetic. The
two new forwarders preserve the extra native call rather than collapsing it.

New code uses locked MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc` against the Japanese TH20 v1.00a Steamless
target. Evidence is in `.analysis/gpt61-front-enable/`: the attested
`enable.asm`, `support.asm`, `profile-leaf.asm` and `interfaces.c`, plus the
earlier producer export in `.analysis/gpt61-front-frame/producer.c`.

`prove_enable.py --canonical` checks whole COFF contributions, every native
instruction head, internal branches and the complete HIGHLOW sets. Existing
canonical callee/data roles, full support bodies and unique literal storage
bind relocations. The float 80 reuses the independently accepted pooled data
role at `0x0056FA30`. The two complete 22-byte handle-array indexing helpers
share an existing physical head and receive no duplicate credit.

Five public declaration headers select 811 old units in 185 captured
providers. **816/816 affected-only canonical comparisons pass from 186 fresh
providers.** All 185 old providers retain their complete runtime contents and
relocation roles without semantic aliases. This also preserves their existing
EH, table and data bindings. Seven affected frontier candidates retain their
complete prior code/roles and remain nonexact; the AnimationPool draw candidate
reuses its unchanged closure. The target, 958 unaffected canonical files and
sixteen prior frontier files retain their hashes. Canonical products are
`build/gpt61-front-enable/Enable.obj` and its receipt. Evidence
files are `replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json` and `frontier-recheck.log`. Source changes require
the affected filters and the complete new-unit proof; shared-header changes
expand through current captured include closures.

Front's boss-profile marker, Dialogue interpreter, grouped-score formatter and
Ascii text enqueue remain the next related implementation frontiers.
