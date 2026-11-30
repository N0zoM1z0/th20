# Infinite Laser motion and phase advance

`LaserInfiniteInf::slot_18` at `0x004D7280` now reproduces the full 1,207-byte
native body, its one-byte alignment and four-entry 16-byte switch table.
Strict comparison covers all 1,224 bytes and 37 relocation fields under
pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict
/sdl /EHsc. Its frame is 0x74 bytes, with GS checking and a plain RET.

## Owner and native behavior

The native entry is Infinite vtable `0x005712E8 + 0x18`. The previous handoff
incorrectly called it Beam. Its accesses to Type1 velocity, angular velocity,
length limit and delay/grow/sustain/shrink durations independently agree with
the Infinite owner. Beam vtable `0x00571374 + 0x18` instead names `0x00412540`;
Line vtable `0x00571148 + 0x18` names `0x004D7750`.

Flag bit 5 suppresses a repeated call, and a null runtime-state allocation
returns zero before setting that flag. Otherwise the method sets bit 5,
clears bit 6 and calls the virtual command interpreter once. Active command
bit 30 either clears when its timer is at most zero or post-decrements that
timer; +0x6CC also decrements inside the active-mask branch. Unlike Curve,
this owner does not drain a set of counted virtual command steppers.

The method advances length toward the Type1 limit, updates direction with
clock-scaled angular velocity, and restores the parameter position. With
parameter flag bit zero set and selected enemy zero available, it uses that
enemy's position instead. It then adds clock-scaled velocity and the planar
radial offset. Repeated clock and selected-enemy calls remain in their
original order.

The switch subtracts two from state and accepts four entries:

| State | Phase |
|---|---|
| 3 | Wait for delay, reset age and enter growth state 4. |
| 4 | Interpolate width; on completion reset age, set full width and immediately process state 2. |
| 2 | Wait for sustain duration; on completion reset age and immediately process shrinking state 5. |
| 5 | Reduce width; return one once the shrink duration is reached. |

The original divisions remain unconditional on the non-completed interpolation
paths. No new duration or allocation guards were introduced.

## Whole-contribution proof and compiler findings

The full body has 338 instruction heads. Ghidra lists 336, omitting the
unreachable jumps at `0x004D763F` and `0x004D76B6`; both are included in the
comparison. The table begins at aligned address `0x004D7738`. Its entries
are anchored to the independently decoded sustain, delay, grow and shrink
blocks at `0x004D767B`, `0x004D75B7`, `0x004D75F5` and `0x004D76BA`.
Each block is corroborated by its own Type1 duration access. Full COFF
contribution length, local-label deltas and PE HIGHLOW positions all agree.

A first switch using fallthrough produced a 1,220-byte contribution. Explicit
phase transfers with an `else` produced 1,228 bytes. Named transfers from
completed growth and sustain, followed by the non-completed path without an
`else`, recover the original jumps and complete 1,224-byte contribution.
Writing the field before the clock/timer conversion in scalar products also
recovers the native register reload order; no temporary shaping locals are
needed. The native x87 conversion returns, float spills and SSE operations
are retained.

All 27 REL32 and ten DIR32 fields are independently bound. Five DIR32 fields
belong to the switch instruction and four table entries; the remaining helper
and data roles use existing canonical bindings. The sole new unit passes
strict replay from its just-completed pinned build. The changed Infinite
header also affects 11 existing units across six captured source providers;
their scoped cold replay passes in full. The combined result is 12/12 units
across seven fresh objects, recorded in `{new,consumer}-replay.log`. The rebuilt
constructor retains 34 vtable entries and names this method at +0x18.

Private evidence is `.analysis/gpt61-infinite-rebuild/`: `rebuild.asm`,
`rebuild.c`, the retained source variants, `accept_advance.py`, `acceptance.log`,
`{new,consumer}-replay.log`, the captured affected-source/unit lists and
`vtable-check.txt`. The canonical object and receipt are
`build/gpt61-infinite-rebuild/Advance.obj` and the adjacent receipt.
