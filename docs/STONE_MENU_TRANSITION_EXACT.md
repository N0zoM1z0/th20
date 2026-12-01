# StoneMenu transition and configuration protocol

Seventeen private contributions reproduce the complete StoneMenu transition,
its configuration helpers and rendering support: 3,031 compared bytes including
the PlayerRecord selector's switch table. Public acceptance is pending the
current affected-only replay and full product/frontier checks. The candidates
are configured in `match-units.toml` and registered as source-present, with
origins recorded separately. They have no new acceptance-ledger credit.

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

## Evidence and pending validation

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
in 458 captured providers. The current filtered replay covers 1,506 units
and builds 461 providers. After it finishes, run `prove.py --canonical`,
`check_products.py` and `recheck_frontiers.py` at reduced priority, serially.
The runtime comparison permits only the exact old-to-new event-wrapper symbol
rename; literal bytes, complete sections and all other roles must agree.
The source checkpoint records the SDK array accessor as library code and
retains pending origins for trivial range/forwarding/color/cursor support. The
three game-specific transition/availability/choice-update bodies have authored
origin classifications, with their new exact credit deferred until the full
validation completes. Two overload display names include their full parameter
lists to distinguish them from existing canonical functions; this metadata
change adds no compiler input or replay scope. The generic Cursor exclusion predicate remains a declared interface;
its next private candidate is `CursorSelection.cpp` in the evidence directory.
