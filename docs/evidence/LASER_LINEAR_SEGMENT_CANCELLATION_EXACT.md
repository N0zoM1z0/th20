# Line and Infinite segment cancellation

Line's 972-byte splitter and Infinite's 742-byte splitter now reproduce their
complete native contributions, including every relocation. Their shared Type0
parameter copy and both compiler EH graphs also match in full. The two game
methods add 1,714 authored exact bytes; the copy and EH helpers have compiler
origin and are excluded from authored progress.

| Contribution | Address | Code bytes | Compared bytes | Heads | Relocations |
| --- | --- | ---: | ---: | ---: | ---: |
| Line splitter | `0x004CE510` | 972 | 972 | 240 | 27 |
| Infinite splitter | `0x004CE220` | 742 | 742 | 204 | 18 |
| Implicit Type0 copy | `0x004C8940` | 244 | 244 | 84 | 1 |
| Line unwind | `0x00569B80` | 8 | 13 | 2 | 1 |
| Line EH handler | `0x00569B8D` | 42 | 42 | 12 | 4 |
| Infinite unwind | `0x00569B40` | 8 | 13 | 2 | 1 |
| Infinite EH handler | `0x00569B4D` | 42 | 42 | 12 | 4 |

## Segment behavior

Both methods read the sampled mask without modifying it and use a doubled
16/2 polar vector as the 16-pixel step. Marked samples are removed; contiguous
unmarked runs become retained or newly created Line segments.

Line snapshots its original position, moves past the marked prefix, reduces
its length and updates the retained parameter `length` and Base +0x80. A
trimmed length must be strictly greater than 24 pixels to survive; otherwise
it enters retirement phase one and returns one. This positive comparison also
preserves the native unordered case. The first retained run updates both the
parent's current length and parameter `length`; a run below 24 pixels enters
phase one, but processing continues and the method returns zero.

Later Line runs copy the complete Type0 parameters, including the real PMR
command vector. Each child receives equal `length` and `field_14`. Only a
length strictly above 24 pixels creates a laser, positioned from the original
snapshot. Even shorter runs still construct and destroy their parameter copy.

Infinite retains its first unmarked run in the parent. A marked prefix sets
the parent's length to zero. Each subsequent unmarked run constructs default
Type0 parameters and creates a Line without the 24-pixel filter. It supplies
speed 8, the parent's angle and width, type/color, remaining length limit,
view index, radial offset zero and both command fields -1. Parent Type1 flag
bit 1 becomes child Type0 bit 0. An entirely unmarked mask returns zero without
changing the parent's length. The forward label joins the two prefix paths at
the shared child-splitting phase.

## Type0 flag and copy evidence

Type0's existing aggregate flag alias now exposes its low bit and remaining
31 bits. The aggregate precedes the raw word in their union. This preserves
the native implicit copy's two accesses at +0x34: aggregate first, then raw
word. No handwritten copy constructor is needed. Its sole call binds to the
existing command-vector copy constructor at `0x0048B2F0`.

A third union member produced a 256-byte copy instead of 244. Keeping two
members but putting the scalar first restored the size while reversing the
two accesses. The maintained aggregate-first view resolves both differences
and supplies Infinite's observed bitfield truncation. Existing explicit
parameter assignments retain their full comparisons.

The first Line candidate incorrectly wrote parameter `field_14` in the
parent; the native +0x708 displacement establishes `length`. The initial
Infinite early return emitted a separate return block. The native flow instead
joins the shared splitting phase from the marked-prefix path and guards the
unmarked-prefix continuation; the source preserves those edges directly.

## Independent proof and replay scope

The complete Type0 copy is uniquely located by all nonrelocation bytes and its
already bound vector-copy call, independently of the new Line caller. Each
complete 55-byte EH contribution is located with its complete 44-byte unwind
and FuncInfo graph. Those metadata blocks begin at `0x005AACD0` for Line and
`0x005AAD80` for Infinite; both HIGHLOW fields match. Each unwind includes its
five owned INT3 bytes and tail-calls the existing Type0 destructor. Handler
cookie checks and CxxFrameHandler3 are independently bound. Existing family
vtable slot +0x38 corroborates each splitter. All body instruction heads,
branches and PE HIGHLOW fields are checked.

The changed `LaserParameters.hpp` occurs in captured include closures for
144 existing units in 61 sources. Together with the seven new units, scoped
fresh replay passes all 151 units in 63 sources. Sixteen supporting code/data
checks also pass against the fresh objects, including the complete new copy/EH
proof. Builds use pinned MSVC
19.44.35211 and the existing x86 C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` profiles, serially at reduced scheduling priority.

Raw native listings, private controls, the independent code/data proof,
include-closure selection and replay log are retained in
`.analysis/gpt61-linear-segments/`. Canonical new objects and receipts are
`build/gpt61-linear-segments/{Line,Infinite}.obj` and adjacent receipt files.
