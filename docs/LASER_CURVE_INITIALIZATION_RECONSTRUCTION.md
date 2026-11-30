# Curve Laser parameter assignment and initialization

The native Type2 parameter assignment at `0x004C8D70` returns a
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

## Initializer frontier

The full initializer remains open. Its path append, interval lookup and both
motion evaluators are already exact; see
[the path equation note](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md).
Next recover its animation routing, point-array setup, runtime-node copy,
allocation failures and final segment storage as one complete native body.
The incoming and runtime path chains share the 0x3C-byte record type but have
separate allocation ownership.
