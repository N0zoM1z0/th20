# Curve Laser parameter assignment and initialization

The complete 2,665-byte Curve initializer at `0x004D3230`, its 40-byte
animation callback at `0x004CF5C0`, and the 278-byte parameter assignment
at `0x004C8D70` are now exact. They are separate maintained C++ owners and
canonical units.

The native Type2 parameter assignment returns a
`LaserType2Parameters` **by value**, not by reference. Its complete 278-byte,
94-instruction body is reconstructed in `src/LaserType2ParametersAssign.cpp`.
The pinned x86 MSVC C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl
/EHsc profile reproduces the whole contribution.

## Assignment ABI and ownership

ECX is the destination parameter record. The first stack argument is the
hidden result pointer at EBP+8; the source reference is at EBP+0xC. The native
body assigns the destination fields in order, calls the PMR command-vector
copy assignment at `0x0047C570`, then copy-constructs the result into the hidden
buffer through the independently exact 256-byte constructor at `0x004C84B0`.
It returns that buffer in EAX and ends with RET 8. The ordinary C++
`return *this` produces the original compiler-generated result-construction
mask; no handwritten ABI wrapper or extra source local is needed.

The 2,665-byte Curve initializer at `0x004D3230` calls this method, receives a
0x5C-byte temporary and destroys it through `0x0048B8B0`. Its assignment
expression must retain that temporary's vector lifetime. Replacing the native
signature with an implicit or conventional reference-returning assignment
would remove a copy construction and the caller's temporary destruction.
The source deliberately preserves assignment-before-result-copy ordering,
including its native allocation and failure behavior.

Both REL32 fields are independently bound to prior canonical units; there
are no DIR32 fields or PE HIGHLOW positions in the body. Private attested
listing and independent replay are under `.analysis/gpt61-curve-init/`,
including `assign.asm` and `accept_assign.py`. The canonical object and receipt
are `build/gpt61-curve-init/Assign.obj` and its adjacent receipt.

The new unit passes fresh canonical replay. All 71 existing units in the
33-source captured `LaserParameters.hpp` include closure also pass cold replay.
The Curve command root's EH metadata remains byte-exact on its rebuilt object.
This 72-unit, 34-object checkpoint is recorded in `assign-new-replay.log`,
`assign-consumer-replay.log` and `assign-root-metadata-check.log`.

## Complete initializer and callback

`LaserCurveInf::initialize_laser` occupies native vtable `0x00571214` slot
`+0x14`. Its entire 2,665-byte contribution has 686 instructions, a 0xE4
frame, GS checking, ESI/EDI saves and RET 4. There is no extra EH code owner:
the by-value assignment result is destroyed immediately after that expression.
The initializer's 41 REL32 and 26 DIR32 fields are independently reconciled,
including all PE HIGHLOW positions.

The method selects the two animation scripts, initializes their flags and
anchors, applies the radial offset, allocates and zeros both arrays, clones
or seeds the path, evaluates the samples, and allocates the segment storage.
The native `LaserCurveInf::animation_script_callback` reads the Laser published
in `Animation::user_data` and replaces the requested script with color+0x20C.
Its complete 40-byte body has 14 instructions and no relocations.

### Recovered storage and lifetime

- `LaserCurvePathPoint` has position at +0x00, velocity at +0x0C, direction
  at +0x18 and speed at +0x1C, with a complete stride of 0x20. Both the
  initializer and the independent sample consumer at `0x004D7050` corroborate
  those roles.
- The draw buffer at Laser+0x132C holds two 28-byte `SpriteTexturedVertex`
  records per sample. The native size expression multiplies by 0x1C before
  doubling; the source retains that actual vertex count.
- The two float stores at Laser+0x84/+0x88 now have float aliases alongside
  their existing raw-word views. The base constructor's original word clears
  and the initializer's float-one stores are both preserved.
- Incoming path records are copied in full 0x3C-byte contributions, including
  their existing backward pointers. The new forward chain is linked through
  `next`; the native code does not rewrite the copied backward pointers.
  Allocation failure returns retain the original order and earlier allocations.
- Sample evaluation retains the preceding-record reads at index-1 and both
  timer-fraction calls. The first successful evaluation uses step flag zero;
  later successful evaluations use flag one.

All four diagnostic labels have unique complete matches in read-only target
storage: `laser.cpp:2597 sprtVERTEXC`, `:2599 LaserCurveVtxInf`,
`:2638 CurveEquationInf` and `:2719 LaserHitDataInf`. Their addresses are found
from literal contents, not from solving the initializer's relocation fields.
The 0.55f scale has a unique 0.55f/0.75f/0.95f read-only context at `0x00571784`.
The complete 12-byte zero-velocity seed at `0x00571068` has a separate native
consumer at `0x004D7050`; its production storage definition remains open.

### Compiler findings and verification

The first complete candidate was 2,640 bytes with a 0xDC frame. A one-case
palette switch and a `while` node-copy traversal restored the native branch
shape and produced 2,653 bytes with a 0xE0 frame. Retaining the actual
20-byte palette-row offset for the color-word read restores the remaining
two instructions, the 0xE4 frame and all 2,665 bytes. Plain indexed access,
array references, signed index casts and equivalent pointer arithmetic did
not preserve that intermediate offset.

The initializer and callback pass complete canonical replay using the objects
from their just-completed pinned builds. All 72 existing units in the two
changed headers' 34-provider closure pass cold replay: 74/74 units across
36 fresh objects in total. Both Line and Curve root EH metadata checks pass
on their rebuilt objects. The compiler's 34-entry Curve vtable also retains
the initializer in native slot +0x14; unreconstructed entries remain unclaimed.
Evidence is retained in `initialize-{new,consumer}-replay.log`,
`initialize-{line,curve}-metadata-check.log` and `initialize-vtable-check.txt`. Independent whole-body/data
anchoring is in `.analysis/gpt61-curve-init/accept_initialize.py`, with original
instructions in `initialize.asm`, `callback.asm` and `zero-seed-consumer.asm`.
Canonical objects and receipts are `build/gpt61-curve-init/{Initialize,Callback}.obj`.

The remaining sample rebuild owner at `0x004D6C40` (1,600 bytes) can now use
these typed records and the already-exact interval/step evaluators. The
separate Line and Infinite initializers also remain open.
