# Curve rectangle hits and Enemy animation selection

Curve virtual +0x28 counts sample points inside a rotated rectangle, records
overlap with the selected Enemy and accumulates per-hit weights in the current
LaserController. The complete natural C++ body at `0x004CB510` matches 1,116
bytes, including its original unreachable branch and all 49 relocation fields.
Its animation-selector dependency and the emitted STL index also match.

| Contribution | Address | Bytes | Heads | Relocations | Origin |
| --- | --- | ---: | ---: | ---: | --- |
| `Enemy::animation` | `0x004D6B80` | 45 | 16 | 2 | Authored |
| `LaserCurveInf::count_rectangle_hits` | `0x004CB510` | 1,116 | 289 | 49 | Authored |
| `vector<EnemyAnimationLink>::operator[]` | `0x0048BCE0` | 33 | 13 | 0 | Library |

## Animation identity and return ABI

The selector indexes `Enemy::state.animations` at Enemy+0x94 and resolves the
leading four-byte AnimationHandle in the selected 20-byte record. It returns
the resulting Animation pointer through EAX, retaining the resolver's existing
stale-handle clearing. The decompiler's void-return hypothesis misses this
value, which the Curve caller consumes with `Animation::sprite_data`.

The 33-byte vector index is independently bound by existing Enemy movement,
animation and bullet-clear consumers. Its complete release-STL emission has
no relocation fields and receives library classification without authored
credit. A masked search of the entire 45-byte selector finds one native
candidate; neither of its incoming Curve call fields determines that binding.

## Rectangle protocol and hit weights

The shared +0x28 declaration now takes center and size references, direction,
mode, argument and a 32-bit overlap pointer, returning an integer hit count.
The native thiscall body ends with `RET 0x18`. Mode is unused; argument applies
the existing `field_6cc` early-exit guard. It retains the three corner/sample
vectors and base-position snapshot observed before sample traversal.

For each sample, an initially zero overlap value enables four separate Enemy
property queries: sprite height, sprite width, position y and position x.
Both dimensions are scaled by 0.75. The sample circle of radius `16 / 2` is
tested against those bounds; success writes integer one through the pointer.
An already nonzero value skips these queries without resetting the output.

The rotated query rectangle independently determines the sample hit count.
A hit starts with weight 15. `field_7c` raises it linearly between 4 and 12,
with a threefold multiplier at 12 or above. The `speed` lane contributes a
second term between 16 and 96, capped using the original 96/16/80 expression.
The source preserves each float-to-integer truncation and the left-to-right
add/multiply order. The resulting weight is added to
`context->laser_controller()->field_4c` for every hit.

## Compiler controls and independent evidence

Pinned MSVC 19.44.35211 uses `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /sdl /EHsc`,
with `/fp:precise` for the rectangle body and `/fp:strict` for the integer-only
selector/index provider. All extents are complete COFF contributions.

The direct nested-argument form produced 1,129 bytes: it computed the radius
division before the Enemy queries, stored an extra float and widened a vector
temporary address. Changing the float profile alone retained that size.
Explicitly evaluating the four Enemy properties before the predicate, and
writing the speed weight with its original left operand first, reproduces
the native 1,116-byte body. These active query results preserve the observed
evaluation sequence.

Ghidra lists 288 rectangle instruction heads. Bounded decoding also verifies
the five-byte unreachable jump at `0x004CB7FC` to `0x004CB94B`, giving 289 heads.
The full comparison includes it and checks every internal branch destination.

Existing Curve constructor evidence binds vtable +0x28. Existing canonical
roles bind the helpers and common constants. The independently attested Line
+0x28 block binds the three newly named constants: its sprite multiply at
`0x004CC2CD` uses 0.75 at `0x00571788`, its compare at `0x004CC4B8` uses 12 at
`0x0056F7A8`, and its divide at `0x004CC565` uses 80 at `0x0056FA30`. All PE
HIGHLOW fields agree in the complete comparisons.

## Affected scope

The pre-edit Enemy/Laser/Curve include closures select 213 existing units in
81 source providers. All 216 canonical comparisons pass after 83 fresh builds,
including the two new sources and three units. No previously stale provider
belongs to this closure. Vtable slots, related EH metadata and the same full
index emission in existing Enemy consumers also pass.
Private evidence is `.analysis/gpt61-curve-rectangle/`: attested listings,
independent constant sites, compiler controls, full relocation proofs and the
captured replay selection. Canonical objects and receipts are
`build/gpt61-curve-rectangle/{EnemyAnimation,Rectangle}.obj` and their adjacent
receipts.
