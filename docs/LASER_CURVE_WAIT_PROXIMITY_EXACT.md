# Curve wait command and local proximity

Two more Curve virtual methods reproduce complete native contributions under
pinned MSVC 19.44.35211 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict
/sdl /EHsc`. Neither requires a shared-interface or layout change.

| Method | Slot | Address | Complete bytes | Heads | Relocations |
| --- | --- | --- | ---: | ---: | ---: |
| `LaserCurveInf::slot_7c` | +0x7C | `0x004D4660` | 123 | 39 | 4 |
| `LaserCurveInf::proximity` | +0x48 | `0x004D46E0` | 272 | 76 | 10 |

## Countdown and command dispatch

The exact command interpreter's opcode 8 sets low active-command bit 8,
initializes storage slot 11's Timer and `word_30`, then continues dispatch.
The sample-rebuild parent calls +0x7C while that bit is active.

This step postfix-decrements the slot-11 Timer before testing `at_most(0)`.
On expiry it clears bit 8 and returns integer one; otherwise it returns zero.
It does not read `word_30`. The source remains in `LaserCommands.cpp` alongside
the existing Curve command steppers. The decompiler's proposed boolean return
is superseded by the native full-EAX one/zero terminal paths.

## Local-coordinate proximity

Proximity subtracts the Laser's current position from the query point, then
rotates by negative Laser angle into a second Vector3. It reuses the first
vector for the rotated point minus radius and adds radius to the second.
The original comparison order rejects:

1. Lower x greater than `field_74`.
2. Lower y greater than `speed / 2`.
3. Upper x below zero.
4. Upper y below `-speed / 2`.

Rejection returns integer zero; overlap returns integer two. Equality remains
inside. This tests radius-expanded intervals against the straight local
rectangle; it does not inspect the Curve sample chain. The source preserves
the separate negation/division expressions, comparison order and two vector
temporaries, including the native handling of unordered float comparisons.

Curve, Infinite and Line vtables all select `0x004D46E0` at +0x48. The base
Laser and Beam instead select `0x00477CE0`. Curve supplies the accepted
canonical 272-byte contribution. The three derived definitions now share one
maintained body in `LaserCurveProximity.cpp`, expanded through a local macro.
Each emits the same complete 272 bytes and ten relocations; the canonical
physical owner and exact ledger entry remain Curve. Base and Beam retain
their own zero-result implementation.

## Evidence and validation

Both first source compiles match the complete extents and all relocation
fields. Existing constructor/destructor evidence independently binds the
vtables, and existing canonical roles bind every helper and constant. Bounded
Ghidra listings and instruction decoding agree on all 115 heads and branch
destinations. PE HIGHLOW coverage agrees, and the complete 16-byte compiler
sign mask also matches its independently bound native constant.

The pre-edit Curve-header closure contains 32 existing units in 19 source
providers. All 34 canonical comparisons pass after 20 fresh builds, including
the two new units and proximity source. Private evidence is
`.analysis/gpt61-curve-tracking/`: attested listings, complete byte/relocation
proofs, captured include selection and scoped replay. Canonical providers are
the existing `build/claude-canonical/LaserCommands.obj` and new
`build/gpt61-curve-tracking/Proximity.obj`, each with its adjacent receipt.

Completing the Line/Infinite definitions changes only the proximity provider.
Its one canonical unit passes a fresh locked-compiler build and full replay.
The two additional emitted overrides separately pass all 272 bytes and ten
existing independent relocation bindings, and all three original family
arrays agree at +0x48. The complete 16-byte sign mask also passes again.
Evidence and the bounded replay log are in `.analysis/gpt61-linear-proximity/`.
No shared headers or ledger inputs change, and the physical fold adds no
duplicate authored credit.
