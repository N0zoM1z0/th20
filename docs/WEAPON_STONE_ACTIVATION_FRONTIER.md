# WeaponStone activation and stage reset

`WeaponStoneInfo::enable` matches the complete 252-byte native
entry at `0x005332B0`, including all 19 relocation fields. The component-state
dispatcher at `0x00534730` matches 99 code bytes plus its owned alignment and
four-entry switch table: 116 bytes with nine relocations. WeaponStoneActivation.cpp
owns these bodies, the four byte setters and the existing range protocol's
increment. WeaponStoneStageReset.cpp now also matches the complete 834-byte
stage reset at `0x005333B0`, with all 40 relocations.

Enable calls TaskInfo's real 20-byte virtual forwarder, configures from the
live player record and conditionally restores four bytes when Game restart
mode is nonzero. The four-component range uses the existing ProgressRanges
protocol. Its setters write PlayerRecord bytes `+2C`, `+2E`, `+2D`, `+2F` for
components 0/default, 1, 2, 3. Each complete 22-byte setter and the 27-byte
IntegerIterator increment are independently matched before binding the
caller's relocations. Switch labels use actual COFF offsets within the full
116-byte contribution, rather than values solved from target pointer fields.

The existing play-owner interface gains a pointer-reader declaration.
The native getter reads its `+1C` pointer and folds with the existing complete
17-byte pointer getter. Enable reads the four observed state bytes at saved
buffer `+EC`. The play owner remains opaque; the declaration adds no storage
or speculative padding. The play owner's complete reconstruction remains
separate work. The 134-byte `configure_from_record` implementation is now
covered by the [complete configuration protocol](WEAPON_STONE_CONFIGURATION_EXACT.md).

Enable finally re-queries `weapon_stone_info(0)` and invokes the stage reset
on that live receiver, rather than assuming it is the entry receiver.
WeaponStone's disable is already a complete 20-byte forwarder at `0x00533700`
in WeaponStoneInfo.cpp and needs no replacement.

## Stage reset and independent support

The 834-byte native reset at `0x005333B0` clears six record fields, resets four
Weapon objects with the observed extra main/passive initialization calls,
resets three timers, phase, mesh pointer, counter and byte `+78`. Two eight-value
record-selected tables set thresholds. A third eight-value table uses the live
stage row. Current progress is halved; when it is at least cap minus 200, that value is
passed to the existing clamping setter. Repeated record lookups and the signed
comparison are preserved.

The four support bodies match completely: counter reset 20 bytes,
byte-78 clear 18, and mutating record clamp readers at `0x00499520` / `0x00513E60`
64 each. The readers clamp fields `+5C` to [0,10000] and `+60` to [0,5000].
The counter clear shares the existing first-word zeroing head at `0x0049DA50`.

The table lifetimes resolve the former three-byte gap. Each record-selected
threshold table lives only in its configuration block. The stage table shares
a block with the ensuing current-progress adjustment and the return. Locked
MSVC naturally emits the three original NOPs while preserving the native
`0xA4` frame, ESI use, array locations and final conditional destination.

The complete 834-byte contribution has 232 instructions, 40 independently
bound relocations and one PE HIGHLOW field. Its whole relocated body has a
unique location in the locked target. Every local branch lands on a reviewed
instruction head; no extent is shortened.

Useful failed forms remain under `.analysis/gpt61-weapon-stone-activation/`:

| Table lifetime | Full reset | Observation |
| --- | ---: | --- |
| Unscoped const, nonconst or `/Z7` | 831 | Three missing NOPs before table initialization |
| Three separate table-only blocks | 835 | Required NOPs appear, but the last block adds one before progress adjustment |
| Two threshold blocks and one complete stage-progress block | 834 | Complete zero-difference comparison |

## Exact scope and retained inputs

Evidence is `.analysis/gpt61-weapon-stone-activation/`: attested native/helper
listings and decompilations, `private-proof.log`, `canonical-proof.log`,
`replay.log`, `products-check.log`, `frontier-recheck.log`, `reset-current.diff`
and the retained private probe sources. Canonical objects and receipts are
under `build/gpt61-weapon-stone-activation/`; closed probe outputs and old
provider snapshots are disposable.

`reset-inputs/` retains all 20 repository headers at the reset receipt's hashes;
`enable-inputs/` retains the 23 headers used by enable. The original reset
PlayerRecord header predates the five state API declarations. Its exact bytes
were recovered and checked against the original receipt before retaining this
separate context. Historical receipts are unchanged. The compiler is locked
MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`; the debug probe adds only `/Z7`.

The captured union for WeaponStoneInfo.hpp, OverlayCounter.hpp, PlayerRecord.hpp
and NativeCardFinishViews.hpp selects 561 existing units in 100 providers.
Ten new physical units add 612 code bytes, with 629 bytes compared including
the dispatcher's owned NOP and table. Only enable and the game-specific
component mapping receive authored credit: 351 bytes. The eight primitive
accessor/increment origins remain under review. Counter reset is an additional
source role for the existing first-word clear, counted once.

The activation checkpoint's scoped replay covers 571 units in 102 fresh
providers. All 100 old providers retain complete runtime bytes and relocation roles. The target and
1,154 unaffected canonical files retain their hashes. Of the eight existing
nonexact frontier providers, only Dialogue, Phase and Progress include changed
headers. Their fresh complete candidate contributions and all runtime sections
remain identical; five unchanged source/include closures reuse valid receipts.
All emitted iterator/range and SDK clamp/less bodies in the new providers also
pass complete comparisons. No whole-graph replay is needed.

The subsequent reset change touches only WeaponStoneStageReset.cpp. Its three
existing units and new reset unit pass `4/4` from one fresh provider. Every
other runtime byte and relocation role in that object is unchanged. The target
and 1,356 unaffected canonical files retain their hashes, including activation's
provider. At reset acceptance, all eight frontier objects, receipts and source/include
closures were unchanged and reused their prior complete comparisons. The later
[effect initializer checkpoint](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md) closes
the Phase and Progress frontiers. The reset adds 834
authored bytes, with no new source-present mapping or duplicate helper credit.

Reset acceptance evidence is `.analysis/gpt61-weapon-stone-reset/`:
`private-proof.log`, `canonical-proof.log`, `replay.log`, `products-check.log`
and `reset-unit.toml`. Its `before/` retains the actual 831-byte public object,
receipt and source from the activation checkpoint; earlier receipts are intact.
The accepted object remains `build/gpt61-weapon-stone-activation/StageReset.obj`.
