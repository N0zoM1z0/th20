# Infinite command dispatcher

Infinite virtual +0x08 now reproduces the complete native dispatcher at
`0x004D12E0`: 350 code bytes, 96 instruction heads and 11 independently
resolved relocations. The full 399-byte contribution also includes its
two-byte NOP, five jump pointers and 27 compressed opcode indices.

## Gates and command effects

Each iteration first checks the unsigned cursor against the real Type1 PMR
command-vector size, then separately checks its signed value against 24. It
fetches the command once and snapshots the opcode. Opcode zero stops without
advancing. A zero command flag also stops while either active-command word is
nonzero; a nonzero command flag bypasses that active-command gate.

| Opcode | Native action |
| --- | --- |
| 7 | Copy operand +0x10 into Laser +0x6CC. |
| 10 | Set the Laser state to 3. |
| 20 | Set or clear Animation 0's flag using operand +0x10, then advance and continue directly. |
| 33 | Assign operand +0x10's low bit to active-command bit 33. |
| Other nonzero values | Advance through the default continuation. |

Opcode 20 retains its separate cursor increment and back edge. The other
cases and default use the common increment. The state command does not reset
the age Timer. This small interpreter neither constructs ownership temporaries
nor emits the exception machinery used by the larger Line/Curve interpreters.

The existing shared high-word bitfield expresses opcode 33's native masking,
shift and scratch-register sequence directly. No shared header changes or
handwritten mask substitute are needed.

## Complete local tables and independent bindings

The compressed range is opcode 7 through 33. Jump pointers begin at
`0x004D1440`; the 27-byte index table begins at `0x004D1454`. The reviewed case
operations identify heads `0x004D13AA` (7), `0x004D139E` (10), `0x004D13BB` (20),
`0x004D13FE` (33) and `0x004D1420` (default). Source-generated local label
positions and compressed selectors reproduce these roles and every table
byte. The comparison includes the native `66 90` alignment instruction.

Existing PMR vector and animation-flag units independently bind the four
external calls. The existing Infinite constructor binds vtable +0x08.
All direct branches reach complete native heads and every PE HIGHLOW field
agrees. The bounded native dispatcher audit reports no omitted Ghidra heads.

## Validation scope

The first natural C++ candidate matches all 399 contribution bytes. Only
`src/LaserInfiniteRunCommands.cpp` is new; its one canonical unit passes a
fresh pinned MSVC 19.44.35211 x86 C++20 build and complete canonical replay
with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc`. The separate
code/table proof also passes against that new object. Jobs run serially at
reduced priority. Existing providers keep their evidence.

Raw listings, source, dispatcher audit, independent proof and replay log are
in `.analysis/gpt61-infinite-dispatch/`. The canonical object and receipt are
`build/gpt61-infinite-dispatch/Dispatch.obj` and its adjacent receipt file.
