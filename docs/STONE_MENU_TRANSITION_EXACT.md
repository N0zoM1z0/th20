# StoneMenu transition and configuration protocol

Seventeen complete canonical units reproduce the StoneMenu transition,
configuration helpers and rendering support: 3,031 compared bytes, including
the PlayerRecord selector's complete switch table. The transition, availability
predicate and choice updater add 1,910 authored bytes. The SDK accessor retains
library classification; other new support origins remain pending.

The locked target is Japanese TH20 v1.00a Steamless. All candidates use MSVC
19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`. The maintained sources are `src/StoneMenuTransition.cpp`,
`src/StoneMenuProgress.cpp` and `src/StoneMenuSupport.cpp`.

## Complete native protocol

`StoneMenuInfo::transition()` at `0x0051A0B0` has 1,490 bytes, 402 instruction
heads and 92 relocations. Mode zero enables visibility and, in Session mode
four, cycles the primary choice modulo eight until its profile is available.
Each choice/availability/update call preserves the original live PlayerRecord
lookup. Four component selections are copied into that record. All nine usage
slots are reset, then components one, two and three are registered separately.

The method creates effect 12 with position `(450,240,0)`, red packed color,
`scalar_24` set to 192 and the observed zero scalar lanes. It resets the age
Timer, sets the category count to five, sends handle event seven and assigns category zero.
The cursor assignment clamps to its current count and advances past excluded
choices, wrapping to zero; a zero count permits direct assignment.

The effect handle receives the stored choice's palette color, then starts a
20-frame color transition toward the current PlayerRecord choice. The native
receiver lookup occurs before argument evaluation; the second handle resolve
and current-color getter remain distinct calls. Mode zero also creates stone
script 27 and selects state one. Mode one resets the Timer and selects state
six. Mode two resets it, selects state eight, creates positioned flag-4 stone
script one at `(1000,800,0)`, and sends descendant event four.

The `OnStatusTextChange` label at `0x0044F9E0` is a spurious MFC signature
match. The complete callee chain establishes an AnimationHandle packed-color
bridge, including handle resolution, the null test and the real Animation
setter's unsigned color operand.

The event-four bridge at `0x00488920` is shared with Card's deferred tick. Its
single maintained body now belongs to `AnimationHandle`; Card calls that
member directly. Its prior 22-byte authored credit is preserved once.

## Storage, checked indexing and useful failed models

The 336-byte constructor at `0x00515B90` independently constructs nine separate
handle members at `C4/C8/CC/D0/D4/D8/DC/E0/E4`. They precede the existing Vector3
at `+E8`, names at `+F4` and descriptions at `+58F4`; the object remains
`0x21104` bytes. The earlier nine-element array model inserted constant-index
arithmetic into first-handle accesses. The initial indexed source emitted
1,574 bytes; a pointer-first version emitted 1,536. Both failed sources and the
latter diff remain private. Separate observed members produce all 1,490 bytes.

The nine-slot Metadata operations call `std::array<uint32_t,9>::at`, including
its real bounds branch and `_Xran` call. Unchecked `operator[]` emits a 22-byte
helper against the native 34 bytes and changes behavior for an invalid slot.
Registration increments used count only while it is below the available count.
The ProgressSaveManager wrappers retain recursive-mutex slot 20, metadata
integrity verification where observed, mode-selected choice storage, original
bounds, and the distinct integrity-update forwarding call. The availability
predicate reads ProgressStatistics `field_40` at profile `+76F0` and returns a
bool through the original cleanup/EH path.

The nine-entry palette is maintained as typed packed colors and uniquely
matches all 36 native bytes at `0x005745A0`. Independent consumers at
`0x005176C2`, `0x00517F00` and `0x00517F55` corroborate the same table. Float
bindings use unique four-byte-aligned constant storage, plus existing canonical
roles. Only the aligned 800.0 occurrence is used as the float binding.

## Evidence and validation

Evidence is under `.analysis/gpt61-stone-menu-transition/`. `native.asm`,
`support.asm`, `owner-leaves.asm`, `leaf.asm`, `constructor.c`, `remaining.c`
and the successful export logs retain the attested native evidence. The first
support decompilation ended on an unrelated nonexistent address after producing
the requested helpers; the later bounded exports succeeded.

`private-proof.log` records all seventeen complete comparisons. `prove.py`
also checks each exported instruction head, internal branch and native HIGHLOW
set. Four guard-bearing functions reproduce their complete 52-byte EH code
graphs and 44-byte metadata, folded with independently accepted guard graphs.
The 16-byte SDK range failure and shared 24-byte iterator constructor also
match completely. Card's migrated wrapper and its 34-byte callback retain
their full contributions. No smaller extent is used to hide a difference.

Nine changed public headers plus Card's owner migration select 1,489 old units
in 458 captured providers. All **1,506/1,506 affected-only comparisons pass
from 461 fresh providers**. `canonical-proof.log` verifies all seventeen new
units, their EH graphs and the transferred Card callback through fresh public
objects. Canonical products are `build/gpt61-stone-menu-transition/Menu.obj`,
`Progress.obj`, `Support.obj` and their original fresh receipts.

The full runtime-section comparison preserves all 456 other old providers,
allowing only the precise Card event-wrapper name transfer. Two providers have
reviewed CString storage reorderings. ProgressFileWrite moves its three local
diagnostics ahead of filename and SDK formatting strings; Curve rectangle
cancellation swaps its allocation diagnostic and `bullet` literal. Each changes
one zero alignment byte. The bounded check verifies the complete byte-block
moves, all symbol offsets, unchanged code and every reference role, and rejects
a changed payload byte or a one-byte reference misbinding. The initial failure
is retained in `products-check-initial.log`; the successful review is in
`products-check.log` and `runtime-differences.json`.

All eight affected frontier candidates retain their complete prior code and
relocation roles, including the 39,764-byte VM, 6,300-byte AnimationPool draw
and 622-byte Dialogue candidates. They remain nonexact. New pairs are under
`build/gpt61-stone-menu-transition/`; `frontier-recheck.log` records their full
comparisons. The target and 420 unaffected canonical files retain their hashes.
No whole-graph replay was run.

`prove.py --canonical` remains the complete new-unit/EH proof recipe. Source
changes require its current affected source filters; shared-header changes
expand through captured include closures. Two overload display names include
full parameter lists to distinguish them from existing functions. Changing
those display names added no compiler input or replay scope.

The Cursor exclusion predicate remains a declared interface at `0x0046A4D0`.
Its next private `std::any_of` candidate is `CursorSelection.cpp` in the same
evidence directory; this acceptance gives that source-absent callee no credit.
