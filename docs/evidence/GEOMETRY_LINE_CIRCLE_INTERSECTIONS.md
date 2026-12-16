# Beam line-circle intersections

The complete 322-byte callee at `0x00454480` now passes canonical replay from
natural C++ under locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. All 90 attested native
instruction heads, internal branches, ten independently bound relocations and
PE HIGHLOW sites agree. There is no owned table, shared tail or EH contribution.
Generic geometry authorship remains unresolved, so this unit adds no authored
exact credit.

## Recovered behavior and expression

The routine copies the circle center into a Vector3, subtracts the line origin
and rotates that copy by the negative line direction. It rejects a perpendicular
distance greater than the radius, a rotated x below negative radius, or a negative
rotated x whose XY squared distance exceeds radius squared. A miss clears both
distance outputs and returns full-EAX zero. Keep the three-lane copy and existing
Vector3 subtraction even though the geometric tests use XY.

On success, it divides the rotated y by the radius, computes the square root of
one minus that ratio squared, and multiplies the result by the radius to obtain
the half-chord. Entry and exit are rotated x minus and plus the half-chord; the
integer result is one. The original comparisons and unchecked division/square
root are preserved.

A named, used square-root result reproduces the native multiplication operand
order. The inline `radius * square_root(...)` candidate has the same 322-byte
extent but reverses two stack operands at offsets `+0x102` and `+0x107`.
Reversing the expression spelling or selecting `/fp:strict` leaves those two
differences. Materializing the root as a calculation value closes them without
changing the frame extent or adding instructions.

## Evidence and validation scope

Evidence is `.analysis/gpt61-beam-circle/`: `native.txt` and its attestation log,
`private-proof.log`, `canonical-build.log`, `canonical-replay.log`,
`canonical-proof.log`, `consumer-replay.log` and `products-check.log`.
`RadiusFirst.cpp` and `SqrtFirst.cpp` preserve the failed expression controls.
The canonical pair is `build/gpt61-beam-circle/Circle.obj`
and its receipt, owned by `geometry_line_circle_intersections`.

The new source changes no shared header or old unit binding. One new provider
is freshly built and completely compared. Existing objects also pass the complete
51-byte forwarding wrapper and 1,652-byte beam comparisons. Every old captured
include closure remains unaffected; the target and 1,490 old canonical, frontier
and private files retain their hashes. The canonical provider also retains the
complete validated private runtime. Existing callee and literal bindings are
reused from independent canonical evidence.
