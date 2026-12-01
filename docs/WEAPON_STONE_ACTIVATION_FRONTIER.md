# WeaponStone activation: private exact callers and reset frontier

The private `WeaponStoneInfo::enable` matches the complete 252-byte native
entry at `0x005332B0`, including all 19 relocation fields. The component-state
dispatcher at `0x00534730` matches 99 code bytes plus its owned alignment and
four-entry switch table: 116 bytes with nine relocations. These sources and
API additions remain private; no canonical exact credit is added yet.

Enable calls TaskInfo's real 20-byte virtual forwarder, configures from the
live player record and conditionally restores four bytes when Game restart
mode is nonzero. The four-component range uses the existing ProgressRanges
protocol. Its setters write PlayerRecord bytes `+2C`, `+2E`, `+2D`, `+2F` for
components 0/default, 1, 2, 3. Each complete 22-byte setter and the 27-byte
IntegerIterator increment are independently matched before binding the
caller's relocations. Switch labels use actual COFF offsets within the full
116-byte contribution, rather than values solved from target pointer fields.

The existing play-owner interface gains a private pointer-reader declaration.
The native getter reads its `+24` pointer and folds with the existing complete
17-byte pointer getter. Enable reads the four observed state bytes at saved
buffer `+EC`. The play owner remains opaque; the declaration adds no storage
or speculative padding. Its complete reconstruction and the 134-byte
`configure_from_record` implementation remain separate work. The latter
already has a genuine declaration and established call binding.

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

The four private support bodies match completely: counter reset 20 bytes,
byte-78 clear 18, and mutating record clamp readers at `0x00499520` / `0x00513E60`
64 each. The readers clamp fields `+5C` to [0,10000] and `+60` to [0,5000].
The counter clear shares the existing first-word zeroing head at `0x0049DA50`.

The reset itself emits 831 bytes with all 40 relocation roles known. Its full
comparison differs by a missing NOP before each of the three local table
initializations. Const tables, nonconst tables and `/Z7` all retain that same
831-byte result. No public reset source or exact unit has been accepted.
Do not repeat those three variants as speculative fixes or add padding.

## Retained inputs and promotion scope

Evidence is `.analysis/gpt61-weapon-stone-activation/`: attested native/helper
listings and decompilations, `enable-probe.log`, `reset-probe.log`,
`reset-nonconst-probe.log`, `reset-debug-probe.log` and the source/probe scripts.
All private jobs are terminal. Objects and original receipts are under
`build/gpt61-weapon-stone-activation/`.

`reset-inputs/` retains all 20 repository headers at the reset receipt's hashes;
`enable-inputs/` retains the 23 headers used by enable. The original reset
PlayerRecord header predates the five state API declarations. Its exact bytes
were recovered and checked against the original receipt before retaining this
separate context. Historical receipts are unchanged. The compiler is locked
MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`; the debug probe adds only `/Z7`.

A prospective union for WeaponStoneInfo.hpp, OverlayCounter.hpp,
PlayerRecord.hpp and NativeCardFinishViews.hpp selects 561 existing exact
units in 100 providers from current captured includes. Capture the actual
baseline and re-derive that closure before public promotion. Public native
source is currently unchanged, so this private investigation's canonical
replay scope is zero. Preserve the reset's nonexact status when promoting
other complete functions, and check affected live frontier inputs separately.
