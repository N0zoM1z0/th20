# Exact Line Laser extended-command dispatcher

The entire original Line virtual command interpreter at `0x004D1470`
(`LaserLineInf` slot +0x08) is reconstructed in
[src/LaserLineRunCommands.cpp](../../src/LaserLineRunCommands.cpp). Its
3,706-byte, 906-instruction body and complete 3,818-byte contribution
(two alignment bytes, 19 jump pointers and 34 compressed indices) match
under MSVC 19.44.35211 with /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict
/sdl /EHsc and C++20. The switch's original cases and default behavior
are documented in [the native dispatch audit](LASER_SLOT08_NATIVE_DISPATCH_AUDIT.md).

## Compiler-context findings

- The first typed whole-function candidate was 3,727 bytes before its
  tables (908 instructions), with the correct 0x178 stack reservation.
  Operand-aligned comparison exposed changes in the opcode-13 branches,
  move construction, cleanup joins and the high command-mask word.
- Keeping the original out-of-line `std::move` specialization declaration
  (already supplied by ShotSharedPtrMoveLegacy.cpp) restores ESI, the
  retained forwarding call and move-argument lifetime. Putting the
  continuation outside the case's local ownership block reproduces its two
  distinct cleanup paths without a third unreachable cleanup.
- Comparing the sentinel to the operand, rather than reversing that
  predicate, restores the original COMISS ordering, branch layout and
  unordered handling. The resulting whole body is 3,706 bytes with all
  906 instruction shapes aligned; 216 ordinary contribution bytes still
  differ, primarily because the receiver and several locals are four bytes
  above their original stack slots.
- Declaring the real empty DebugAllocator before allocate_shared (rather
  than passing a temporary) moves its byte slot from EBP-0x4D to EBP-0x11,
  and restores the shared_ptr at EBP-0x1C, ShotParameters at EBP-0x44 and
  this at EBP-0x48. Only eight ordinary bytes remain, in the final mask
  write and loop increment. This is a cross-case compiler-frame effect,
  not an instruction-by-instruction patch.
- The native high-word update assigns a single bit. The shared Laser
  command mask now exposes a word view and a bitfield view of its existing
  eight-byte union. Assigning bit 33 directly restores the final scratch
  register choices and all ordinary bytes. Existing steppers use the
  same typed low-word view instead of reinterpret_cast.

## Whole contribution and ownership

All 108 code/table relocation fields match (76 REL32 and 32 DIR32).
External call/data roles use prior independent canonical symbol bindings.
The newly observed BulletCommand vector _Unchecked_begin instantiation
matches the complete 26-byte folded body at 0x00414F30 with its 8-byte
_Unfancy_maybe_null identity helper at 0x0040B280; neither is counted twice.
Local label targets are checked against the independently audited native
jump and index tables. The target body has one virtual erase(0,0) call.

The 55-byte complete generated EH code (8-byte cleanup plus five INT3,
then 42-byte cookie/frame handler) has a unique masked .text match at
0x00569C40. The handler begins at 0x00569C4D. The single-state 44-byte
unwind table and FuncInfo have a unique .rdata match at 0x005AACFC after
binding the independently located cleanup. FuncInfo is at 0x005AAD04;
both metadata HIGHLOW fields and every ordinary byte agree. The cleanup
and handler have separate canonical units and compiler/exclude origins.
The game root adds exactly 3,706 authored bytes.

The private measurement and independent anchoring script is
`.analysis/laser-big-session/accept_line.py`. Its probe object is
`build/gptweb-laser-session/Line.obj`. For cold verification use
`scripts/repo-python scripts/replay-exact-units.py --source src/LaserLineRunCommands.cpp`.
No full graph replay is required.

The Curve virtual at 0x004D0380 shares part of this protocol but has a
different command gate, copy count and path-node commands. It remains a
separate reconstruction target; do not factor its different behavior
into the exact Line interpreter.

A later statement-shaped control (named speed temporaries and explicit
angle/speed branches) regenerated a 3,753-byte body with a 0x174 frame.
It also reversed the original floating-point comparisons. That control
was rejected; the exact candidate was rebuilt from its preserved source,
rather than accepting the earlier structural result on a changed file.

The shared LaserParameters.hpp and Line declaration change affected 27
previously configured source objects. All 60/60 existing exact units
cold-replayed, including the six command-array/stepper units. The three
new Line units separately cold-replayed 3/3. Tracking validation passed.
